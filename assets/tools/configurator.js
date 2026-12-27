(function () {
  const PORTS = ["P0", "P1", "P2", "P3", "P4"];
  const PORT_SFRS = {
    P0MDIN: "0xF1",
    P0MDOUT: "0xA4",
    P0SKIP: "0xD4",
    P1MDIN: "0xF2",
    P1MDOUT: "0xA5",
    P1SKIP: "0xD5",
    P2MDIN: "0xF3",
    P2MDOUT: "0xA6",
    P2SKIP: "0xD6",
    P3MDIN: "0xF4",
    P3MDOUT: "0xA7",
    P3SKIP: "0xDF",
    P4MDIN: "0xF5",
    P4MDOUT: "0xAE",
  };

  const TIMER_MODE_OPTIONS = [
    { value: 0, label: "Mode 0 (13-bit)" },
    { value: 1, label: "Mode 1 (16-bit)" },
    { value: 2, label: "Mode 2 (8-bit auto reload)" },
    { value: 3, label: "Mode 3" },
  ];

  const ADC_START_SOURCES = [
    { value: 0, label: "כתיבה ל-AD0BUSY" },
    { value: 1, label: "גלישת Timer 0" },
    { value: 2, label: "גלישת Timer 2" },
    { value: 3, label: "גלישת Timer 1" },
    { value: 4, label: "CNVSTR חיצוני" },
    { value: 5, label: "גלישת Timer 3" },
    { value: 6, label: "גלישת Timer 4" },
    { value: 7, label: "גלישת Timer 5" },
  ];

  const PCA_CLOCK_SOURCES = [
    { value: 0, label: "SYSCLK/12" },
    { value: 1, label: "SYSCLK/4" },
    { value: 2, label: "Timer 0 overflow" },
    { value: 3, label: "ECI falling edge" },
    { value: 4, label: "SYSCLK" },
    { value: 5, label: "External clock / 8" },
  ];

  const steps = [
    { key: "watchdog", label: "1. Watchdog / PCA" },
    { key: "crossbar", label: "2. Crossbar" },
    { key: "ports", label: "3. PxMDIn / PxMDOut" },
    { key: "timers", label: "4. Timers" },
    { key: "interrupts", label: "5. Interrupts" },
    { key: "adc", label: "6. ADC" },
    { key: "summary", label: "7. תוצאות" },
  ];

  const createPortState = () =>
    PORTS.reduce((acc, port) => {
      acc[port] = Array.from({ length: 8 }, (_, bit) => ({
        id: `${port}.${bit}`,
        label: `${port}.${bit}`,
        mode: "digital",
        output: "open-drain",
        skip: false,
        role: "",
      }));
      return acc;
    }, {});

  const state = {
    activeStep: 0,
    watchdog: {
      idleSuspend: false,
      enabled: false,
      lock: false,
      clockSource: 0,
      overflowInterrupt: false,
      runCounter: true,
    },
    crossbar: {
      weakPullupsDisabled: false,
      enabled: true,
      uart0: true,
      spi0: false,
      smb0: false,
      sysclk: false,
      cp0: false,
      cp0a: false,
      cp1: false,
      cp1a: false,
      t0: false,
      t1: false,
      eci: false,
      pcaModules: 0,
      uart1: false,
      smb1: false,
    },
    ports: createPortState(),
    timers: {
      timer0: {
        mode: 1,
        gate: false,
        counter: false,
        run: true,
        useSysclk: false,
        interruptEnabled: false,
        initialValue: "0x0000",
      },
      timer1: {
        mode: 1,
        gate: false,
        counter: false,
        run: false,
        useSysclk: false,
        interruptEnabled: false,
        initialValue: "0x0000",
      },
      timer2: {
        split: false,
        run: false,
        lowByteInterrupt: false,
        useSysclk: false,
        useExternalDiv8: false,
        interruptEnabled: false,
        reload: "0x0000",
        value: "0x0000",
      },
      timer3: {
        split: false,
        captureMode: "none",
        run: false,
        lowByteInterrupt: false,
        useSysclk: false,
        useExternalDiv8: false,
        interruptEnabled: false,
        reload: "0x0000",
        value: "0x0000",
      },
      timer4: {
        split: false,
        run: false,
        lowByteInterrupt: false,
        useSysclk: false,
        useExternalDiv8: false,
        interruptEnabled: false,
        reload: "0x0000",
        value: "0x0000",
      },
      timer5: {
        split: false,
        run: false,
        lowByteInterrupt: false,
        useSysclk: false,
        useExternalDiv8: false,
        interruptEnabled: false,
        reload: "0x0000",
        value: "0x0000",
      },
    },
    interrupts: {
      ea: true,
      ext0: false,
      ext1: false,
      uart0: false,
      spi0: false,
      smbus0: false,
      usb0: false,
      cmp0: false,
      cmp1: false,
      uart1: false,
      smbus1: false,
      vbus: false,
    },
    adc: {
      enabled: false,
      delayedTrack: false,
      leftJustify: false,
      conversionInterrupt: false,
      windowInterrupt: false,
      startSource: 0,
      sarClock: 31,
    },
    pca: {
      modules: Array.from({ length: 5 }, () => ({
        pwm16: false,
        ecom: false,
        capp: false,
        capn: false,
        mat: false,
        tog: false,
        pwm: false,
        eccf: false,
      })),
      interruptEnabled: false,
    },
  };

  function parseHex(value, max) {
    const cleaned = String(value || "").trim().replace(/^0x/i, "");
    const parsed = Number.parseInt(cleaned || "0", 16);
    if (Number.isNaN(parsed)) {
      return 0;
    }
    return Math.min(Math.max(parsed, 0), max);
  }

  function toHex(value, width = 2) {
    return `0x${value.toString(16).toUpperCase().padStart(width, "0")}`;
  }

  function toBinary(value, width = 8) {
    return value.toString(2).padStart(width, "0");
  }

  function bit(bool, shift) {
    return (bool ? 1 : 0) << shift;
  }

  function splitWord(value) {
    return { low: value & 0xff, high: (value >> 8) & 0xff };
  }

  function buildTimerControl(timer, name) {
    const base = timer.lowByteInterrupt ? 0x20 : 0x00;
    if (name === "timer2") {
      return base | bit(timer.split, 3) | bit(timer.run, 2) | bit(!timer.useSysclk && timer.useExternalDiv8, 0);
    }
    if (name === "timer3") {
      return (
        base |
        bit(timer.captureMode === "lfo", 4) |
        bit(timer.split, 3) |
        bit(timer.run, 2) |
        bit(timer.captureMode === "sof", 1) |
        bit(!timer.useSysclk && timer.useExternalDiv8, 0)
      );
    }
    if (name === "timer4" || name === "timer5") {
      return base | bit(timer.split, 3) | bit(timer.run, 2) | bit(!timer.useSysclk && timer.useExternalDiv8, 0);
    }
    return 0;
  }

  function calculateRegisters() {
    const registers = [];

    const pca0md =
      bit(state.watchdog.idleSuspend, 7) |
      bit(state.watchdog.enabled, 6) |
      bit(state.watchdog.lock, 5) |
      ((state.watchdog.clockSource & 0x07) << 1) |
      bit(state.watchdog.overflowInterrupt, 0);
    const pca0cn = bit(state.watchdog.runCounter, 6);

    registers.push({ name: "PCA0MD", address: "0xD9", value: pca0md, description: "PCA mode + watchdog source/lock" });
    registers.push({ name: "PCA0CN", address: "0xD8", value: pca0cn, description: "PCA run control" });

    const xbr0 =
      bit(state.crossbar.cp1a, 7) |
      bit(state.crossbar.cp1, 6) |
      bit(state.crossbar.cp0a, 5) |
      bit(state.crossbar.cp0, 4) |
      bit(state.crossbar.sysclk, 3) |
      bit(state.crossbar.smb0, 2) |
      bit(state.crossbar.spi0, 1) |
      bit(state.crossbar.uart0, 0);
    const xbr1 =
      bit(state.crossbar.weakPullupsDisabled, 7) |
      bit(state.crossbar.enabled, 6) |
      bit(state.crossbar.t1, 5) |
      bit(state.crossbar.t0, 4) |
      bit(state.crossbar.eci, 3) |
      (state.crossbar.pcaModules & 0x07);
    const xbr2 = bit(state.crossbar.smb1, 1) | bit(state.crossbar.uart1, 0);

    registers.push({ name: "XBR0", address: "0xE1", value: xbr0, description: "Crossbar register 0" });
    registers.push({ name: "XBR1", address: "0xE2", value: xbr1, description: "Crossbar register 1" });
    registers.push({ name: "XBR2", address: "0xE3", value: xbr2, description: "Crossbar register 2" });

    PORTS.forEach((port) => {
      const pins = state.ports[port];
      let mdin = 0;
      let mdout = 0;
      let skip = 0;

      pins.forEach((pin, index) => {
        if (pin.mode !== "analog") {
          mdin |= 1 << index;
        } else {
          skip |= 1 << index;
        }
        if (pin.mode !== "analog" && pin.output === "push-pull") {
          mdout |= 1 << index;
        }
        if (pin.skip) {
          skip |= 1 << index;
        }
      });

      registers.push({ name: `${port}MDIN`, address: PORT_SFRS[`${port}MDIN`], value: mdin, description: `${port} digital/analog input mode` });
      registers.push({ name: `${port}MDOUT`, address: PORT_SFRS[`${port}MDOUT`], value: mdout, description: `${port} push-pull/open-drain` });
      if (PORT_SFRS[`${port}SKIP`]) {
        registers.push({ name: `${port}SKIP`, address: PORT_SFRS[`${port}SKIP`], value: skip, description: `${port} crossbar skip` });
      }
    });

    const ckcon =
      bit(state.timers.timer3.useSysclk, 7) |
      bit(state.timers.timer3.useSysclk, 6) |
      bit(state.timers.timer2.useSysclk, 5) |
      bit(state.timers.timer2.useSysclk, 4) |
      bit(state.timers.timer1.useSysclk, 3) |
      bit(state.timers.timer0.useSysclk, 2);
    const tmod =
      bit(state.timers.timer1.gate, 7) |
      bit(state.timers.timer1.counter, 6) |
      ((state.timers.timer1.mode & 0x03) << 4) |
      bit(state.timers.timer0.gate, 3) |
      bit(state.timers.timer0.counter, 2) |
      (state.timers.timer0.mode & 0x03);
    const tcon = bit(state.timers.timer1.run, 6) | bit(state.timers.timer0.run, 4);

    registers.push({ name: "CKCON", address: "0x8E", value: ckcon, description: "Clock selection for T0-T3" });
    registers.push({ name: "TMOD", address: "0x89", value: tmod, description: "Timer 0/1 mode register" });
    registers.push({ name: "TCON", address: "0x88", value: tcon, description: "Timer 0/1 run control" });

    const timer0Split = splitWord(parseHex(state.timers.timer0.initialValue, 0xffff));
    const timer1Split = splitWord(parseHex(state.timers.timer1.initialValue, 0xffff));
    registers.push({ name: "TL0", address: "0x8A", value: timer0Split.low, description: "Timer 0 low byte" });
    registers.push({ name: "TH0", address: "0x8C", value: timer0Split.high, description: "Timer 0 high byte" });
    registers.push({ name: "TL1", address: "0x8B", value: timer1Split.low, description: "Timer 1 low byte" });
    registers.push({ name: "TH1", address: "0x8D", value: timer1Split.high, description: "Timer 1 high byte" });

    [
      ["timer2", "TMR2", "0", "0xC8", "0xCA", "0xCB", "0xCC", "0xCD"],
      ["timer3", "TMR3", "0", "0x91", "0x92", "0x93", "0x94", "0x95"],
      ["timer4", "TMR4", "F", "0x91", "0x92", "0x93", "0x94", "0x95"],
      ["timer5", "TMR5", "F", "0xC8", "0xCA", "0xCB", "0xCC", "0xCD"],
    ].forEach(([key, label, page, cnAddr, rllAddr, rlhAddr, lAddr, hAddr]) => {
      const timer = state.timers[key];
      const reload = splitWord(parseHex(timer.reload, 0xffff));
      const value = splitWord(parseHex(timer.value, 0xffff));
      registers.push({ name: `${label}CN`, address: `${cnAddr} / page ${page}`, value: buildTimerControl(timer, key), description: `${label} control` });
      registers.push({ name: `${label}RLL`, address: `${rllAddr} / page ${page}`, value: reload.low, description: `${label} reload low` });
      registers.push({ name: `${label}RLH`, address: `${rlhAddr} / page ${page}`, value: reload.high, description: `${label} reload high` });
      registers.push({ name: `${label}L`, address: `${lAddr} / page ${page}`, value: value.low, description: `${label} low byte` });
      registers.push({ name: `${label}H`, address: `${hAddr} / page ${page}`, value: value.high, description: `${label} high byte` });
    });

    const ie =
      bit(state.interrupts.ea, 7) |
      bit(state.interrupts.spi0, 6) |
      bit(state.timers.timer2.interruptEnabled, 5) |
      bit(state.interrupts.uart0, 4) |
      bit(state.timers.timer1.interruptEnabled, 3) |
      bit(state.interrupts.ext1, 2) |
      bit(state.timers.timer0.interruptEnabled, 1) |
      bit(state.interrupts.ext0, 0);
    const eie1 =
      bit(state.timers.timer3.interruptEnabled, 7) |
      bit(state.interrupts.cmp1, 6) |
      bit(state.interrupts.cmp0, 5) |
      bit(state.pca.interruptEnabled, 4) |
      bit(state.adc.conversionInterrupt, 3) |
      bit(state.adc.windowInterrupt, 2) |
      bit(state.interrupts.usb0, 1) |
      bit(state.interrupts.smbus0, 0);
    const eie2 =
      bit(state.timers.timer5.interruptEnabled, 5) |
      bit(state.timers.timer4.interruptEnabled, 4) |
      bit(state.interrupts.smbus1, 3) |
      bit(state.interrupts.uart1, 1) |
      bit(state.interrupts.vbus, 0);

    registers.push({ name: "IE", address: "0xA8", value: ie, description: "Main interrupt enable register" });
    registers.push({ name: "EIE1", address: "0xE6", value: eie1, description: "Extended interrupt enable 1" });
    registers.push({ name: "EIE2", address: "0xE7", value: eie2, description: "Extended interrupt enable 2" });

    const adc0cf = ((state.adc.sarClock & 0x1f) << 3) | bit(state.adc.leftJustify, 2);
    const adc0cn = bit(state.adc.enabled, 7) | bit(state.adc.delayedTrack, 6) | (state.adc.startSource & 0x07);
    registers.push({ name: "ADC0CF", address: "0xBC", value: adc0cf, description: "ADC clock and justify" });
    registers.push({ name: "ADC0CN", address: "0xE8", value: adc0cn, description: "ADC enable and start source" });

    state.pca.modules.forEach((moduleState, index) => {
      const value =
        bit(moduleState.pwm16, 7) |
        bit(moduleState.ecom, 6) |
        bit(moduleState.capp, 5) |
        bit(moduleState.capn, 4) |
        bit(moduleState.mat, 3) |
        bit(moduleState.tog, 2) |
        bit(moduleState.pwm, 1) |
        bit(moduleState.eccf, 0);
      registers.push({ name: `PCA0CPM${index}`, address: toHex(0xda + index), value, description: `PCA module ${index} mode` });
    });

    return registers;
  }

  function outputRow(register) {
    return `<tr><td>${register.name}</td><td>${register.address}</td><td><strong>${toHex(register.value)}</strong></td><td><code>${toBinary(register.value)}</code></td><td>${register.description}</td></tr>`;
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

  function renderWatchdogStep() {
    return `
      <div class="c8051-grid two">
        <label><input type="checkbox" data-bind="watchdog.enabled"> הפעל Watchdog דרך PCA Module 4</label>
        <label><input type="checkbox" data-bind="watchdog.lock"> נעל Watchdog (WDLCK)</label>
        <label><input type="checkbox" data-bind="watchdog.idleSuspend"> עצור ב-Idle (CIDL)</label>
        <label><input type="checkbox" data-bind="watchdog.runCounter"> הפעל מונה PCA (CR)</label>
        <label><input type="checkbox" data-bind="watchdog.overflowInterrupt"> אפשר פסיקת גלישת PCA (ECF)</label>
        <label>מקור שעון PCA / Watchdog
          <select data-bind="watchdog.clockSource">
            ${PCA_CLOCK_SOURCES.map((option) => `<option value="${option.value}">${option.label}</option>`).join("")}
          </select>
        </label>
      </div>
      <p class="c8051-note">האוגרים המרכזיים בשלב הזה הם <code>PCA0MD</code> ו-<code>PCA0CN</code>.</p>`;
  }

  function renderCrossbarStep() {
    return `
      <div class="c8051-grid three">
        <label><input type="checkbox" data-bind="crossbar.enabled"> Enable Crossbar (XBARE)</label>
        <label><input type="checkbox" data-bind="crossbar.weakPullupsDisabled"> Disable weak pullups</label>
        <label><input type="checkbox" data-bind="crossbar.sysclk"> SYSCLK output</label>
        <label><input type="checkbox" data-bind="crossbar.uart0"> UART0</label>
        <label><input type="checkbox" data-bind="crossbar.uart1"> UART1</label>
        <label><input type="checkbox" data-bind="crossbar.spi0"> SPI0</label>
        <label><input type="checkbox" data-bind="crossbar.smb0"> SMB0</label>
        <label><input type="checkbox" data-bind="crossbar.smb1"> SMB1</label>
        <label><input type="checkbox" data-bind="crossbar.t0"> T0 pin</label>
        <label><input type="checkbox" data-bind="crossbar.t1"> T1 pin</label>
        <label><input type="checkbox" data-bind="crossbar.eci"> PCA ECI</label>
        <label><input type="checkbox" data-bind="crossbar.cp0"> CP0</label>
        <label><input type="checkbox" data-bind="crossbar.cp0a"> CP0 async</label>
        <label><input type="checkbox" data-bind="crossbar.cp1"> CP1</label>
        <label><input type="checkbox" data-bind="crossbar.cp1a"> CP1 async</label>
        <label>מספר יציאות PCA על Crossbar
          <select data-bind="crossbar.pcaModules">
            <option value="0">0</option>
            <option value="1">CEX0</option>
            <option value="2">CEX0-CEX1</option>
            <option value="3">CEX0-CEX2</option>
            <option value="4">CEX0-CEX3</option>
            <option value="5">CEX0-CEX4</option>
          </select>
        </label>
      </div>
      <p class="c8051-note">Crossbar צריך להיות פעיל כדי ש-P0..P3 יעבדו כיציאות. P4 נשאר GPIO רגיל.</p>`;
  }

  function renderPortsStep() {
    return PORTS.map((port) => `
      <section class="c8051-section">
        <h3>${port}</h3>
        <table class="c8051-table compact">
          <thead><tr><th>Pin</th><th>Mode</th><th>Output</th><th>Skip</th><th>Connection / role</th></tr></thead>
          <tbody>
            ${state.ports[port].map((pin, index) => `
              <tr>
                <td>${pin.label}</td>
                <td><select data-bind="ports.${port}.${index}.mode"><option value="digital">Digital</option><option value="analog">Analog</option></select></td>
                <td><select data-bind="ports.${port}.${index}.output"><option value="open-drain">Open-drain</option><option value="push-pull">Push-pull</option></select></td>
                <td><input type="checkbox" data-bind="ports.${port}.${index}.skip"></td>
                <td><input type="text" data-bind="ports.${port}.${index}.role" placeholder="לדוגמה: ADC0.3 / LED / UART"></td>
              </tr>`).join("")}
          </tbody>
        </table>
      </section>`).join("");
  }

  function renderTimersStep() {
    return `
      <section class="c8051-section">
        <h3>Timer 0 / Timer 1</h3>
        <div class="c8051-grid two">
          ${["timer0", "timer1"].map((key, idx) => `
            <div class="c8051-card">
              <h4>Timer ${idx}</h4>
              <label>Mode<select data-bind="timers.${key}.mode">${TIMER_MODE_OPTIONS.map((option) => `<option value="${option.value}">${option.label}</option>`).join("")}</select></label>
              <label><input type="checkbox" data-bind="timers.${key}.gate"> GATE</label>
              <label><input type="checkbox" data-bind="timers.${key}.counter"> Counter mode (C/T=1)</label>
              <label><input type="checkbox" data-bind="timers.${key}.useSysclk"> Clock from SYSCLK</label>
              <label><input type="checkbox" data-bind="timers.${key}.run"> Run (TR)</label>
              <label><input type="checkbox" data-bind="timers.${key}.interruptEnabled"> Enable interrupt</label>
              <label>Initial value<input type="text" data-bind="timers.${key}.initialValue" placeholder="0x0000"></label>
            </div>`).join("")}
        </div>
      </section>
      <section class="c8051-section">
        <h3>Timer 2-5</h3>
        <div class="c8051-grid two">
          ${["timer2", "timer3", "timer4", "timer5"].map((key, idx) => `
            <div class="c8051-card">
              <h4>Timer ${idx + 2}</h4>
              <label><input type="checkbox" data-bind="timers.${key}.split"> Split mode</label>
              <label><input type="checkbox" data-bind="timers.${key}.useSysclk"> Clock from SYSCLK</label>
              <label><input type="checkbox" data-bind="timers.${key}.useExternalDiv8"> External clock / 8</label>
              <label><input type="checkbox" data-bind="timers.${key}.run"> Run</label>
              <label><input type="checkbox" data-bind="timers.${key}.lowByteInterrupt"> Low-byte interrupt</label>
              <label><input type="checkbox" data-bind="timers.${key}.interruptEnabled"> Enable interrupt</label>
              ${key === "timer3" ? `<label>Capture mode<select data-bind="timers.${key}.captureMode"><option value="none">None</option><option value="sof">USB SOF</option><option value="lfo">LFO falling edge</option></select></label>` : ""}
              <label>Reload value<input type="text" data-bind="timers.${key}.reload" placeholder="0x0000"></label>
              <label>Current value<input type="text" data-bind="timers.${key}.value" placeholder="0x0000"></label>
            </div>`).join("")}
        </div>
      </section>`;
  }

  function renderInterruptsStep() {
    return `
      <div class="c8051-grid three">
        <label><input type="checkbox" data-bind="interrupts.ea"> EA - global interrupts</label>
        <label><input type="checkbox" data-bind="interrupts.ext0"> EX0</label>
        <label><input type="checkbox" data-bind="interrupts.ext1"> EX1</label>
        <label><input type="checkbox" data-bind="interrupts.uart0"> ES0</label>
        <label><input type="checkbox" data-bind="interrupts.uart1"> ES1</label>
        <label><input type="checkbox" data-bind="interrupts.spi0"> ESPI0</label>
        <label><input type="checkbox" data-bind="interrupts.smbus0"> ESMB0</label>
        <label><input type="checkbox" data-bind="interrupts.smbus1"> ESMB1</label>
        <label><input type="checkbox" data-bind="interrupts.usb0"> EUSB0</label>
        <label><input type="checkbox" data-bind="interrupts.vbus"> EVBUS</label>
        <label><input type="checkbox" data-bind="interrupts.cmp0"> ECP0</label>
        <label><input type="checkbox" data-bind="interrupts.cmp1"> ECP1</label>
        <label><input type="checkbox" data-bind="pca.interruptEnabled"> EPCA0</label>
      </div>
      <p class="c8051-note">פסיקות של Timers ו-ADC מופעלות מתוך המסכים שלהם ונכנסות אוטומטית ל-IE/EIE1/EIE2.</p>`;
  }

  function renderAdcStep() {
    return `
      <div class="c8051-grid two">
        <label><input type="checkbox" data-bind="adc.enabled"> Enable ADC0</label>
        <label><input type="checkbox" data-bind="adc.delayedTrack"> Delayed track (AD0TM)</label>
        <label><input type="checkbox" data-bind="adc.leftJustify"> Left justify result</label>
        <label><input type="checkbox" data-bind="adc.conversionInterrupt"> Enable conversion interrupt</label>
        <label><input type="checkbox" data-bind="adc.windowInterrupt"> Enable window interrupt</label>
        <label>Start source<select data-bind="adc.startSource">${ADC_START_SOURCES.map((option) => `<option value="${option.value}">${option.label}</option>`).join("")}</select></label>
        <label>SAR clock divider field (AD0SC 0-31)<input type="number" min="0" max="31" data-bind="adc.sarClock"></label>
      </div>
      <section class="c8051-section">
        <h3>PCA modules</h3>
        <div class="c8051-grid two">
          ${state.pca.modules.map((_, index) => `
            <div class="c8051-card">
              <h4>PCA Module ${index}</h4>
              <label><input type="checkbox" data-bind="pca.modules.${index}.pwm16"> PWM16</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.ecom"> ECOM</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.capp"> CAPP</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.capn"> CAPN</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.mat"> MAT</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.tog"> TOG</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.pwm"> PWM</label>
              <label><input type="checkbox" data-bind="pca.modules.${index}.eccf"> ECCF</label>
            </div>`).join("")}
        </div>
      </section>`;
  }

  function renderSummaryStep() {
    const registers = calculateRegisters();
    const codeLines = registers.map((register) => `${register.name} = ${toHex(register.value)};`);
    return `
      <div class="c8051-summary">
        <div class="c8051-code-block"><h3>פלט מהיר לקוד</h3><pre>${codeLines.join("\n")}</pre></div>
        <div class="c8051-code-block"><h3>הערות</h3><ul><li>האפליקציה מכוונת ל-C8051F380 בגרסת 48 פין.</li><li>כל שינוי מעדכן מיד את ערכי האוגרים.</li><li>לטיימרים 2-5 נשמרים גם ערכי reload וגם ערכי counter נוכחיים.</li><li>Crossbar ו-Port Skip מוצגים גם יחד כדי להקל על בניית מיפוי.</li></ul></div>
      </div>
      <table class="c8051-table">
        <thead><tr><th>Register</th><th>Address</th><th>Hex</th><th>Binary</th><th>Description</th></tr></thead>
        <tbody>${registers.map(outputRow).join("")}</tbody>
      </table>`;
  }

  function renderStepBody(stepKey) {
    switch (stepKey) {
      case "watchdog": return renderWatchdogStep();
      case "crossbar": return renderCrossbarStep();
      case "ports": return renderPortsStep();
      case "timers": return renderTimersStep();
      case "interrupts": return renderInterruptsStep();
      case "adc": return renderAdcStep();
      case "summary": return renderSummaryStep();
      default: return "";
    }
  }

  function bindInputs(root) {
    root.querySelectorAll("[data-bind]").forEach((element) => {
      const path = element.getAttribute("data-bind");
      const currentValue = getValueByPath(path);
      if (element.type === "checkbox") {
        element.checked = Boolean(currentValue);
      } else {
        element.value = currentValue;
      }
      element.addEventListener("input", (event) => {
        const target = event.currentTarget;
        let nextValue;
        if (target.type === "checkbox") {
          nextValue = target.checked;
        } else if (target.type === "number") {
          nextValue = Number(target.value);
        } else if (target.tagName === "SELECT") {
          nextValue = /^-?\d+$/.test(target.value) ? Number(target.value) : target.value;
        } else {
          nextValue = target.value;
        }
        setValueByPath(path, nextValue);
        render(root);
      });
    });
  }

  function render(root) {
    const activeStep = steps[state.activeStep];
    root.innerHTML = `
      <div class="c8051-shell">
        <header class="c8051-header">
          <div>
            <p class="c8051-kicker">C8051F380 configurator</p>
            <h2>C8051F380 Register Builder</h2>
            <p>מחשבון שלב-אחר-שלב לאוגרי Watchdog, Crossbar, Ports, Timers, Interrupts, ADC ו-PCA.</p>
          </div>
          <div class="c8051-badge">48-pin MCU</div>
        </header>
        <nav class="c8051-steps">
          ${steps.map((step, index) => `<button type="button" class="c8051-step ${index === state.activeStep ? "is-active" : ""}" data-step-index="${index}">${step.label}</button>`).join("")}
        </nav>
        <main class="c8051-panel">
          <div class="c8051-panel-header"><h3>${activeStep.label}</h3><p>כל שינוי מעדכן מיד את ערכי האוגרים.</p></div>
          <div class="c8051-panel-body">${renderStepBody(activeStep.key)}</div>
        </main>
        <footer class="c8051-actions">
          <button type="button" class="c8051-secondary" data-action="prev" ${state.activeStep === 0 ? "disabled" : ""}>הקודם</button>
          <button type="button" class="c8051-primary" data-action="next" ${state.activeStep === steps.length - 1 ? "disabled" : ""}>הבא</button>
        </footer>
      </div>`;

    root.querySelectorAll("[data-step-index]").forEach((button) => {
      button.addEventListener("click", () => {
        state.activeStep = Number(button.getAttribute("data-step-index"));
        render(root);
      });
    });

    const prev = root.querySelector('[data-action="prev"]');
    const next = root.querySelector('[data-action="next"]');
    if (prev) {
      prev.addEventListener("click", () => {
        state.activeStep = Math.max(0, state.activeStep - 1);
        render(root);
      });
    }
    if (next) {
      next.addEventListener("click", () => {
        state.activeStep = Math.min(steps.length - 1, state.activeStep + 1);
        render(root);
      });
    }
    bindInputs(root);
  }

  document.addEventListener("DOMContentLoaded", () => {
    document.querySelectorAll("[data-c8051-configurator]").forEach((root) => render(root));
  });
})();
