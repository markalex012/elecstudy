(function () {
  const CLOCK_OPTIONS = [
    { id: "int48", hz: 48000000, label: "Internal HF oscillator 48 MHz", flscl: 0x90, clksel: 0x03, oscicn: 0xC3, note: "Internal HF oscillator direct SYSCLK" },
    { id: "int24", hz: 24000000, label: "Internal HF oscillator 24 MHz", flscl: 0x80, clksel: 0x02, oscicn: 0xC3, note: "Internal HF oscillator /2 selected in CLKSEL" },
    { id: "int12", hz: 12000000, label: "Internal HF oscillator 12 MHz", flscl: 0x80, clksel: 0x00, oscicn: 0xC3, note: "Internal HF oscillator /4 with IFCN=11" },
    { id: "int6", hz: 6000000, label: "Internal HF oscillator 6 MHz", flscl: 0x80, clksel: 0x00, oscicn: 0xC2, note: "Internal HF oscillator /4 with IFCN=10" },
    { id: "int3", hz: 3000000, label: "Internal HF oscillator 3 MHz", flscl: 0x80, clksel: 0x00, oscicn: 0xC1, note: "Internal HF oscillator /4 with IFCN=01" },
    { id: "int1_5", hz: 1500000, label: "Internal HF oscillator 1.5 MHz", flscl: 0x80, clksel: 0x00, oscicn: 0xC0, note: "Internal HF oscillator /4 with IFCN=00" },
    { id: "lf80k", hz: 80000, label: "Internal LF oscillator 80 kHz", flscl: 0x80, clksel: 0x04, oscicn: 0xC0, note: "Internal LF oscillator selected in CLKSEL" },
    { id: "ext12", hz: 12000000, label: "External crystal / oscillator 12 MHz", flscl: 0x80, clksel: 0x01, oscicn: 0xC0, note: "External source selected; OSCXCN setup is also required" },
    { id: "ext24", hz: 24000000, label: "External crystal / oscillator 24 MHz", flscl: 0x80, clksel: 0x01, oscicn: 0xC0, note: "External source selected; OSCXCN setup is also required" },
    { id: "ext30", hz: 30000000, label: "External crystal / oscillator 30 MHz", flscl: 0x90, clksel: 0x01, oscicn: 0xC0, note: "External source selected; OSCXCN setup is also required" },
  ];

  const TIMER01_MODES = [
    { value: 0, label: "Mode 0 (13-bit)" },
    { value: 1, label: "Mode 1 (16-bit)" },
    { value: 2, label: "Mode 2 (8-bit auto reload)" },
    { value: 3, label: "Mode 3" },
  ];

  const PORTS = ["P0", "P1", "P2", "P3", "P4"];
  const PORT_LABELS = PORTS.flatMap((port) =>
    Array.from({ length: 8 }, (_, bit) => `${port}.${bit}`)
  );
  const ADC_CHANNELS = PORT_LABELS.filter((label) => !label.startsWith("P4."));
  const PCA_CHANNELS = [0, 1, 2, 3, 4];

  function isAnalogCapable(port) {
    return port !== "P4";
  }

  const state = {
    clockSource: "int24",
    crossbarEnabled: true,
    ports: PORTS.reduce((acc, port) => {
      acc[port] = Array.from({ length: 8 }, () => ({
        digital: true,
        pushPull: false,
        skip: false,
      }));
      return acc;
    }, {}),
    interrupts: {
      int0Enabled: false,
      int0Mode: "edge",
      int0Pin: "P0.0",
      int1Enabled: false,
      int1Mode: "edge",
      int1Pin: "P0.1",
    },
    timer0: {
      enabled: false,
      mode: 1,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    timer1: {
      enabled: false,
      mode: 1,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    timer2: {
      enabled: false,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    timer3: {
      enabled: false,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    timer4: {
      enabled: false,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    timer5: {
      enabled: false,
      useSysclk: false,
      interrupt: false,
      delayValue: 1,
      delayUnit: "ms",
    },
    uart: {
      enabled: false,
      baud: 9600,
      dataBits: 8,
      txPushPull: true,
    },
    pca: {
      enabled: false,
      channel: 0,
      dutyPercent: 50,
      outputPushPull: true,
    },
    adc: {
      enabled: false,
      leftJustify: false,
      interrupt: false,
    },
  };

  function bit(enabled, shift) {
    return (enabled ? 1 : 0) << shift;
  }

  function parseHex(value) {
    const cleaned = String(value || "").trim().replace(/^0x/i, "");
    const parsed = Number.parseInt(cleaned || "0", 16);
    return Number.isNaN(parsed) ? 0 : parsed;
  }

  function toHex(value, width = 2) {
    return `0x${(value & ((1 << (width * 4)) - 1)).toString(16).toUpperCase().padStart(width, "0")}`;
  }

  function toBinary(value, width = 8) {
    return (value >>> 0).toString(2).padStart(width, "0");
  }

  function splitWord(value) {
    return {
      low: value & 0xff,
      high: (value >> 8) & 0xff,
    };
  }

  function getTimerClock(clockHz, useSysclk) {
    return useSysclk ? clockHz : Math.max(1, Math.floor(clockHz / 12));
  }

  function delayToCounts(clockHz, delayValue, delayUnit, useSysclk) {
    const clock = getTimerClock(clockHz, useSysclk);
    const seconds = delayUnit === "us" ? Number(delayValue) / 1000000 : Number(delayValue) / 1000;
    return Math.max(1, Math.round(clock * seconds));
  }

  function timerStartValue(maxCount, counts) {
    const normalized = Math.max(1, Math.min(maxCount, counts));
    return (maxCount - normalized) & (maxCount - 1);
  }

  function pinParts(label) {
    const [port, bitString] = label.split(".");
    return { port, bit: Number(bitString) };
  }

  function markPin(targetPorts, label, changes) {
    const { port, bit } = pinParts(label);
    const entry = targetPorts[port][bit];
    Object.assign(entry, changes);
  }

  function buildEffectivePorts() {
    const effectivePorts = JSON.parse(JSON.stringify(state.ports));

    PORTS.forEach((port) => {
      if (!isAnalogCapable(port)) {
        effectivePorts[port].forEach((pin) => {
          pin.digital = true;
        });
      }
    });

    if (state.uart.enabled) {
      markPin(effectivePorts, "P0.4", { pushPull: state.uart.txPushPull });
      markPin(effectivePorts, "P0.5", { digital: true });
    }

    if (state.pca.enabled) {
      const pcaPins = ["P0.0", "P0.1", "P0.2", "P0.3", "P0.4"];
      markPin(effectivePorts, pcaPins[state.pca.channel], { pushPull: state.pca.outputPushPull });
    }

    return effectivePorts;
  }

  function getChangedPortRegisters() {
    const effectivePorts = buildEffectivePorts();
    const registers = [];

    PORTS.forEach((port) => {
      let mdin = 0;
      let mdout = 0;
      let skip = 0;
      let changedMdin = false;
      let changedMdout = false;
      let changedSkip = false;

      effectivePorts[port].forEach((pin, bitIndex) => {
        if (pin.digital) {
          mdin |= 1 << bitIndex;
        } else {
          changedMdin = true;
        }

        if (pin.pushPull) {
          mdout |= 1 << bitIndex;
          changedMdout = true;
        }

        if (pin.skip || !pin.digital) {
          skip |= 1 << bitIndex;
          changedSkip = true;
        }
      });

      if (changedMdin) {
        registers.push({ name: `${port}MDIN`, value: mdin, address: "port", note: `${port} analog pins` });
      }
      if (changedMdout) {
        registers.push({ name: `${port}MDOUT`, value: mdout, address: "port", note: `${port} push-pull outputs` });
      }
      if (changedSkip && port !== "P4") {
        registers.push({ name: `${port}SKIP`, value: skip, address: "port", note: `${port} skipped by crossbar` });
      }
    });

    return registers;
  }

  function calculateUartReload(clockHz, baud) {
    const reload = 256 - Math.round(clockHz / (baud * 32));
    return Math.max(0, Math.min(255, reload));
  }

  function calculatePcaCapture(dutyPercent) {
    const clamped = Math.max(0, Math.min(100, Number(dutyPercent) || 0));
    return Math.round(255 - (clamped / 100) * 255) & 0xff;
  }

  function findAdcChannelFromPorts() {
    for (const port of ["P0", "P1", "P2", "P3"]) {
      for (let bitIndex = 0; bitIndex < 8; bitIndex += 1) {
        if (!state.ports[port][bitIndex].digital) {
          return { port, bit: bitIndex, label: `${port}.${bitIndex}` };
        }
      }
    }
    return null;
  }

  function calculateRegisters() {
    const registers = [];
    const selectedClock = CLOCK_OPTIONS.find((option) => option.id === state.clockSource) || CLOCK_OPTIONS[0];
    const clockHz = selectedClock.hz;

    registers.push({ name: "FLSCL", value: selectedClock.flscl, address: "0xB6", note: `Clock setup for ${selectedClock.label}` });
    registers.push({ name: "CLKSEL", value: selectedClock.clksel, address: "0xA9", note: selectedClock.note });
    registers.push({ name: "OSCICN", value: selectedClock.oscicn, address: "0xB2", note: selectedClock.note });

    registers.push({
      name: "PCA0MD",
      op: "and-not",
      mask: "0x40",
      code: "PCA0MD &= ~0x40;",
      note: "Always disable watchdog",
    });

    const xbarEnabled = state.crossbarEnabled || state.uart.enabled || state.pca.enabled;
    const xbr0 = bit(state.uart.enabled, 0);
    const xbr1 =
      bit(xbarEnabled, 6) |
      (state.pca.enabled ? ((state.pca.channel + 1) & 0x07) : 0);

    if (state.uart.enabled) {
      registers.push({ name: "XBR0", value: xbr0, address: "0xE1", note: "Enable UART0 on crossbar" });
    }
    if (xbarEnabled) {
      registers.push({ name: "XBR1", value: xbr1, address: "0xE2", note: "Crossbar enable and PCA outputs" });
    }

    const anyInterruptEnabled =
      state.interrupts.int0Enabled ||
      state.interrupts.int1Enabled ||
      state.timer0.interrupt ||
      state.timer1.interrupt ||
      state.timer2.interrupt ||
      state.timer3.interrupt ||
      state.timer4.interrupt ||
      state.timer5.interrupt ||
      state.adc.interrupt;

    const ie =
      bit(anyInterruptEnabled, 7) |
      bit(state.timer2.interrupt, 5) |
      bit(state.timer1.interrupt, 3) |
      bit(state.interrupts.int1Enabled, 2) |
      bit(state.timer0.interrupt, 1) |
      bit(state.interrupts.int0Enabled, 0);

    const eie1 = bit(state.timer3.interrupt, 7) | bit(state.adc.interrupt, 3);

    const eie2 = bit(state.timer5.interrupt, 5) | bit(state.timer4.interrupt, 4);

    if (ie !== 0) {
      registers.push({ name: "IE", value: ie, address: "0xA8", note: "Enabled interrupts only" });
    }
    if (eie1 !== 0) {
      registers.push({ name: "EIE1", value: eie1, address: "0xE6", note: "Extended interrupts" });
    }
    if (eie2 !== 0) {
      registers.push({ name: "EIE2", value: eie2, address: "0xE7", note: "Timer 4/5 interrupts" });
    }

    let tcon = 0;
    if (state.interrupts.int0Enabled || state.interrupts.int1Enabled) {
      let it01cf = 0;
      if (state.interrupts.int0Enabled) {
        tcon |= bit(state.interrupts.int0Mode === "edge", 0);
        const int0 = pinParts(state.interrupts.int0Pin);
        it01cf |= bit(int0.port === "P1", 7) | ((int0.bit & 0x07) << 4);
      }
      if (state.interrupts.int1Enabled) {
        tcon |= bit(state.interrupts.int1Mode === "edge", 2);
        const int1 = pinParts(state.interrupts.int1Pin);
        it01cf |= bit(int1.port === "P1", 3) | (int1.bit & 0x07);
      }
      registers.push({ name: "IT01CF", value: it01cf, address: "0xE4", note: "INT0 / INT1 pin selection" });
    }

    let tmod = 0;
    let ckcon = 0;

    if (state.timer0.enabled) {
      tmod |= state.timer0.mode & 0x03;
      tcon |= bit(true, 4);
      ckcon |= bit(state.timer0.useSysclk, 2);
      const timer0Max = state.timer0.mode === 0 ? 0x2000 : state.timer0.mode === 2 || state.timer0.mode === 3 ? 0x100 : 0x10000;
      const timer0Counts = delayToCounts(clockHz, state.timer0.delayValue, state.timer0.delayUnit, state.timer0.useSysclk);
      const split = splitWord(timerStartValue(timer0Max, timer0Counts));
      registers.push({ name: "TL0", value: split.low, address: "0x8A", note: "Timer0 start low byte" });
      registers.push({ name: "TH0", value: split.high, address: "0x8C", note: "Timer0 start high byte" });
    }

    if (state.timer1.enabled && !state.uart.enabled) {
      tmod |= (state.timer1.mode & 0x03) << 4;
      tcon |= bit(true, 6);
      ckcon |= bit(state.timer1.useSysclk, 3);
      const timer1Max = state.timer1.mode === 0 ? 0x2000 : state.timer1.mode === 2 || state.timer1.mode === 3 ? 0x100 : 0x10000;
      const timer1Counts = delayToCounts(clockHz, state.timer1.delayValue, state.timer1.delayUnit, state.timer1.useSysclk);
      const split = splitWord(timerStartValue(timer1Max, timer1Counts));
      registers.push({ name: "TL1", value: split.low, address: "0x8B", note: "Timer1 start low byte" });
      registers.push({ name: "TH1", value: split.high, address: "0x8D", note: "Timer1 start high byte" });
    }

    if (state.uart.enabled) {
      const uartReload = calculateUartReload(clockHz, Number(state.uart.baud));
      tmod = (tmod & 0x0f) | 0x20;
      ckcon |= 0x08;
      registers.push({ name: "SCON0", value: state.uart.dataBits === 9 ? 0xD0 : 0x50, address: "0x98", note: `UART0 ${state.uart.dataBits}-bit mode` });
      registers.push({ name: "TH1", value: uartReload, address: "0x8D", note: `UART0 baud reload for ${state.uart.baud}` });
      registers.push({ name: "TL1", value: uartReload, address: "0x8B", note: "Copy TH1 to TL1" });
      tcon |= bit(true, 6);
    }

    if (tmod !== 0) {
      registers.push({ name: "TMOD", value: tmod, address: "0x89", note: "Timer 0/1 mode setup" });
    }
    if (tcon !== 0) {
      registers.push({ name: "TCON", value: tcon, address: "0x88", note: "INT mode and timer run bits" });
    }
    if (ckcon !== 0) {
      registers.push({ name: "CKCON", value: ckcon, address: "0x8E", note: "Use SYSCLK for selected timers" });
    }

    [
      ["timer2", "TMR2", "0"],
      ["timer3", "TMR3", "0"],
      ["timer4", "TMR4", "F"],
      ["timer5", "TMR5", "F"],
    ].forEach(([key, label, page]) => {
      const timer = state[key];
      if (!timer.enabled) {
        return;
      }
      const counts = delayToCounts(clockHz, timer.delayValue, timer.delayUnit, timer.useSysclk);
      const reloadValue = timerStartValue(0x10000, counts);
      const cn =
        bit(timer.interrupt, 5) |
        bit(true, 2) |
        bit(!timer.useSysclk, 0);
      const reload = splitWord(reloadValue);
      registers.push({ name: `${label}CN`, value: cn, address: `page ${page}`, note: `${label} enable` });
      registers.push({ name: `${label}RLL`, value: reload.low, address: `page ${page}`, note: `${label} reload low` });
      registers.push({ name: `${label}RLH`, value: reload.high, address: `page ${page}`, note: `${label} reload high` });
    });

    if (state.pca.enabled) {
      const pcaModule = Number(state.pca.channel);
      const pwmCapture = calculatePcaCapture(state.pca.dutyPercent);
      registers.push({ name: "PCA0CN", value: 0x40, address: "0xD8", note: "Run PCA counter" });
      registers.push({ name: `PCA0CPM${pcaModule}`, value: 0x42, address: toHex(0xda + pcaModule), note: "8-bit PWM mode" });
      registers.push({ name: `PCA0CPH${pcaModule}`, value: pwmCapture, address: "PCA", note: "PWM duty cycle" });
    }

    if (state.adc.enabled) {
      const adcChannel = findAdcChannelFromPorts();
      const adc0cn = 0x80;
      const adc0cf = bit(state.adc.leftJustify, 2) | (0x1f << 3);
      registers.push({ name: "ADC0CN", value: adc0cn, address: "0xE8", note: "Enable ADC" });
      registers.push({ name: "ADC0CF", value: adc0cf, address: "0xBC", note: "Basic SAR clock setup" });
      if (adcChannel) {
        const channelIndex = ["P0", "P1", "P2", "P3"].indexOf(adcChannel.port) * 8 + adcChannel.bit;
        registers.push({ name: "AMX0P", value: channelIndex, address: "0xBB", note: `ADC input derived from Ports: ${adcChannel.label}` });
      }
    }

    registers.push(...getChangedPortRegisters());

    const deduped = [];
    const seen = new Set();
    registers.forEach((register) => {
      const key = `${register.name}:${register.op || "set"}`;
      if (seen.has(key)) {
        for (let index = deduped.length - 1; index >= 0; index -= 1) {
          if (deduped[index].name === register.name && (deduped[index].op || "set") === (register.op || "set")) {
            deduped[index] = register;
            return;
          }
        }
      } else {
        seen.add(key);
        deduped.push(register);
      }
    });

    return deduped;
  }

  function getSelectedClock() {
    return CLOCK_OPTIONS.find((option) => option.id === state.clockSource) || CLOCK_OPTIONS[0];
  }

  function getClockSummary() {
    const selectedClock = getSelectedClock();
    let divider = "No extra divider";

    if (selectedClock.id === "int48") {
      divider = "HFOSC direct";
    } else if (selectedClock.id === "int24") {
      divider = "HFOSC / 2";
    } else if (selectedClock.id === "int12") {
      divider = "HFOSC / 4";
    } else if (selectedClock.id === "int6") {
      divider = "HFOSC / 8";
    } else if (selectedClock.id === "int3") {
      divider = "HFOSC / 16";
    } else if (selectedClock.id === "int1_5") {
      divider = "HFOSC / 32";
    } else if (selectedClock.id === "lf80k") {
      divider = "Internal LF oscillator path";
    } else if (selectedClock.id.startsWith("ext")) {
      divider = "External oscillator path";
    }

    return {
      label: selectedClock.label,
      hz: selectedClock.hz,
      divider,
      flscl: selectedClock.flscl,
      clksel: selectedClock.clksel,
      oscicn: selectedClock.oscicn,
      note: selectedClock.note,
    };
  }

  function renderRegisterRow(register) {
    if (register.op === "and-not") {
      return `<tr><td>${register.name}</td><td>${register.code}</td><td>-</td><td>-</td><td>${register.note}</td></tr>`;
    }
    return `<tr><td>${register.name}</td><td>${toHex(register.value)}</td><td><code>${toBinary(register.value)}</code></td><td>${register.address}</td><td>${register.note}</td></tr>`;
  }

  function getValueByPath(path) {
    return path.split(".").reduce((acc, key) => acc[key], state);
  }

  function setValueByPath(path, value) {
    const keys = path.split(".");
    const last = keys.pop();
    const target = keys.reduce((acc, key) => acc[key], state);
    target[last] = value;
  }

  function renderPortMatrix() {
    return PORTS.map((port) => `
      <section class="c8051-section">
        <h3>${port}</h3>
        <table class="c8051-table compact">
          <thead><tr><th>Pin</th><th>Digital</th><th>Push-pull</th><th>Skip</th></tr></thead>
          <tbody>
            ${state.ports[port].map((_, bit) => `
              <tr>
                <td>${port}.${bit}</td>
                <td><input type="checkbox" data-bind="ports.${port}.${bit}.digital" ${!isAnalogCapable(port) ? "checked disabled" : ""}></td>
                <td><input type="checkbox" data-bind="ports.${port}.${bit}.pushPull"></td>
                <td><input type="checkbox" data-bind="ports.${port}.${bit}.skip"></td>
              </tr>`).join("")}
          </tbody>
        </table>
      </section>`).join("");
  }

  function render(root) {
    const registers = calculateRegisters();
    const clockSummary = getClockSummary();
    root.innerHTML = `
      <div class="c8051-shell">
        <header class="c8051-header">
          <div>
            <p class="c8051-kicker">Simplified mode</p>
            <h2>C8051F380 Basic Crossbar</h2>
            <p>Shows only the registers that actually need to be changed.</p>
          </div>
          <div class="c8051-badge">watchdog off</div>
        </header>

        <main class="c8051-panel">
          <div class="c8051-panel-body">
            <section class="c8051-section">
              <h3>1. Clock</h3>
              <label>Crystal / clock option
                <select data-bind="clockSource">
                  ${CLOCK_OPTIONS.map((option) => `<option value="${option.id}">${option.label}</option>`).join("")}
                </select>
              </label>
              <p class="c8051-note">The selected clock is used for UART and timer calculations.</p>
              <div class="c8051-code-block">
                <h4>Clock summary</h4>
                <p><strong>SYSCLK:</strong> ${clockSummary.label} (${clockSummary.hz} Hz)</p>
                <p><strong>Divider path:</strong> ${clockSummary.divider}</p>
                <p><strong>FLSCL:</strong> ${toHex(clockSummary.flscl)}</p>
                <p><strong>CLKSEL:</strong> ${toHex(clockSummary.clksel)}</p>
                <p><strong>OSCICN:</strong> ${toHex(clockSummary.oscicn)}</p>
                <p class="c8051-note">${clockSummary.note}</p>
              </div>
            </section>

            <section class="c8051-section">
              <h3>2. Crossbar and INT0 / INT1</h3>
              <div class="c8051-grid two">
                <label><input type="checkbox" data-bind="crossbarEnabled"> Crossbar enable</label>
                <div></div>
                <label><input type="checkbox" data-bind="interrupts.int0Enabled"> INT0 enable</label>
                <label>INT0 pin<select data-bind="interrupts.int0Pin">${["P0.0","P0.1","P0.2","P0.3","P1.0","P1.1","P1.2","P1.3"].map((pin) => `<option value="${pin}">${pin}</option>`).join("")}</select></label>
                <label>INT0 mode<select data-bind="interrupts.int0Mode"><option value="edge">Edge</option><option value="level">Level</option></select></label>
                <div></div>
                <label><input type="checkbox" data-bind="interrupts.int1Enabled"> INT1 enable</label>
                <label>INT1 pin<select data-bind="interrupts.int1Pin">${["P0.0","P0.1","P0.2","P0.3","P1.0","P1.1","P1.2","P1.3"].map((pin) => `<option value="${pin}">${pin}</option>`).join("")}</select></label>
                <label>INT1 mode<select data-bind="interrupts.int1Mode"><option value="edge">Edge</option><option value="level">Level</option></select></label>
              </div>
            </section>

            <section class="c8051-section">
              <h3>3. Timer 0 / Timer 1</h3>
              <div class="c8051-grid two">
                ${["timer0", "timer1"].map((key, index) => `
                  <div class="c8051-card">
                    <h4>Timer ${index}</h4>
                    <label><input type="checkbox" data-bind="${key}.enabled"> Enable</label>
                    <label>Mode<select data-bind="${key}.mode">${TIMER01_MODES.map((option) => `<option value="${option.value}">${option.label}</option>`).join("")}</select></label>
                    <label><input type="checkbox" data-bind="${key}.useSysclk"> Use SYSCLK</label>
                    <label><input type="checkbox" data-bind="${key}.interrupt"> Enable interrupt</label>
                    <label>Delay value<input type="number" min="1" data-bind="${key}.delayValue"></label>
                    <label>Delay unit<select data-bind="${key}.delayUnit"><option value="ms">ms</option><option value="us">us</option></select></label>
                  </div>`).join("")}
              </div>
            </section>

            <section class="c8051-section">
              <h3>4. Timer 2 / 3 / 4 / 5</h3>
              <div class="c8051-grid two">
                ${["timer2", "timer3", "timer4", "timer5"].map((key) => `
                  <div class="c8051-card">
                    <h4>${key.toUpperCase()}</h4>
                    <label><input type="checkbox" data-bind="${key}.enabled"> Enable</label>
                    <label><input type="checkbox" data-bind="${key}.useSysclk"> Use SYSCLK</label>
                    <label><input type="checkbox" data-bind="${key}.interrupt"> Enable interrupt</label>
                    <label>Delay value<input type="number" min="1" data-bind="${key}.delayValue"></label>
                    <label>Delay unit<select data-bind="${key}.delayUnit"><option value="ms">ms</option><option value="us">us</option></select></label>
                  </div>`).join("")}
              </div>
            </section>

            <section class="c8051-section">
              <h3>5. UART</h3>
              <div class="c8051-grid two">
                <label><input type="checkbox" data-bind="uart.enabled"> Enable UART0</label>
                <label><input type="checkbox" data-bind="uart.txPushPull"> TX push-pull</label>
                <label>Baud rate
                  <select data-bind="uart.baud">
                    ${[9600,19200,38400,57600,115200].map((baud) => `<option value="${baud}">${baud}</option>`).join("")}
                  </select>
                </label>
                <label>Data bits<select data-bind="uart.dataBits"><option value="8">8-bit</option><option value="9">9-bit</option></select></label>
                <p class="c8051-note">For simplicity UART0 uses Timer1 as the baud-rate generator.</p>
              </div>
            </section>

            <section class="c8051-section">
              <h3>6. PCA PWM</h3>
              <div class="c8051-grid two">
                <label><input type="checkbox" data-bind="pca.enabled"> Enable PCA PWM</label>
                <label>PCA channel<select data-bind="pca.channel">${PCA_CHANNELS.map((channel) => `<option value="${channel}">CEX${channel}</option>`).join("")}</select></label>
                <label>Duty cycle %<input type="number" min="0" max="100" data-bind="pca.dutyPercent"></label>
                <label><input type="checkbox" data-bind="pca.outputPushPull"> PWM pin push-pull</label>
              </div>
            </section>

            <section class="c8051-section">
              <h3>7. ADC</h3>
              <div class="c8051-grid two">
                <label><input type="checkbox" data-bind="adc.enabled"> Enable ADC</label>
                <label><input type="checkbox" data-bind="adc.leftJustify"> Left justify</label>
                <label><input type="checkbox" data-bind="adc.interrupt"> ADC interrupt</label>
                <p class="c8051-note">ADC input is derived from the first analog pin selected in Ports 0..3.</p>
              </div>
            </section>

            <section class="c8051-section">
              <h3>8. Ports 0..4</h3>
              <p class="c8051-note">You can adjust ports manually. Automatic changes from UART / PCA / ADC are also applied.</p>
              ${renderPortMatrix()}
            </section>

            <section class="c8051-section">
              <h3>Changed Registers Only</h3>
              <table class="c8051-table">
                <thead><tr><th>Register</th><th>Value / Operation</th><th>Binary</th><th>Address</th><th>Why it changed</th></tr></thead>
                <tbody>${registers.map(renderRegisterRow).join("")}</tbody>
              </table>
            </section>
          </div>
        </main>
      </div>`;

    root.querySelectorAll("[data-bind]").forEach((element) => {
      const path = element.getAttribute("data-bind");
      const currentValue = getValueByPath(path);
      if (element.type === "checkbox") {
        element.checked = Boolean(currentValue);
      } else {
        element.value = currentValue;
      }

      if (element.disabled) {
        return;
      }

      element.addEventListener("input", (event) => {
        const target = event.currentTarget;
        let nextValue = target.value;
        if (target.type === "checkbox") {
          nextValue = target.checked;
        } else if (target.type === "number") {
          nextValue = Number(target.value);
        } else if (/^-?\d+$/.test(target.value)) {
          nextValue = Number(target.value);
        }
        setValueByPath(path, nextValue);
        render(root);
      });
    });
  }

  document.addEventListener("DOMContentLoaded", () => {
    document.querySelectorAll("[data-c8051-basic-crossbar]").forEach((root) => render(root));
  });
})();
