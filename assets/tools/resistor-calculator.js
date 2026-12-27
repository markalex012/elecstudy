(function () {
  const COLOR_ORDER = [
    "black",
    "brown",
    "red",
    "orange",
    "yellow",
    "green",
    "blue",
    "violet",
    "gray",
    "white",
    "gold",
    "silver",
    "none",
  ];

  const COLOR_META = {
    black: { label: "Black", hex: "#1f2937", digit: 0, multiplierPower: 0 },
    brown: { label: "Brown", hex: "#7c4a21", digit: 1, multiplierPower: 1, tolerance: "1%" },
    red: { label: "Red", hex: "#c7332d", digit: 2, multiplierPower: 2, tolerance: "2%" },
    orange: { label: "Orange", hex: "#f07f24", digit: 3, multiplierPower: 3 },
    yellow: { label: "Yellow", hex: "#f2c230", digit: 4, multiplierPower: 4 },
    green: { label: "Green", hex: "#2f9e5b", digit: 5, multiplierPower: 5, tolerance: "0.5%" },
    blue: { label: "Blue", hex: "#2b6de0", digit: 6, multiplierPower: 6, tolerance: "0.25%" },
    violet: { label: "Violet", hex: "#7a3fc2", digit: 7, multiplierPower: 7, tolerance: "0.1%" },
    gray: { label: "Gray", hex: "#8b95a7", digit: 8, multiplierPower: 8, tolerance: "0.05%" },
    white: { label: "White", hex: "#f7fafc", digit: 9, multiplierPower: 9 },
    gold: { label: "Gold", hex: "#c9a227", multiplierPower: -1, tolerance: "5%" },
    silver: { label: "Silver", hex: "#b7bec9", multiplierPower: -2, tolerance: "10%" },
    none: { label: "No band", hex: "#e5e7eb", tolerance: "20%" },
  };

  const DIGIT_COLORS = COLOR_ORDER.filter((key) => Number.isInteger(COLOR_META[key].digit));
  const MULTIPLIER_COLORS = COLOR_ORDER.filter((key) => Number.isInteger(COLOR_META[key].multiplierPower));
  const TOLERANCE_COLORS = COLOR_ORDER.filter((key) => typeof COLOR_META[key].tolerance === "string");

  const state = {
    mode: "decode",
    bandCount: 4,
    decode: {
      sig1: "yellow",
      sig2: "violet",
      sig3: "black",
      multiplier: "red",
      tolerance: "gold",
    },
    encode: {
      value: "4.7",
      unit: "k",
      tolerance: "gold",
    },
  };

  function escapeHtml(value) {
    return String(value)
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;")
      .replace(/'/g, "&#39;");
  }

  function buildOptions(keys, selectedKey, suffixFn) {
    return keys
      .map((key) => {
        const meta = COLOR_META[key];
        const suffix = suffixFn ? suffixFn(meta) : "";
        const selected = key === selectedKey ? " selected" : "";
        return `<option value="${key}"${selected}>${escapeHtml(meta.label + suffix)}</option>`;
      })
      .join("");
  }

  function parseResistanceInput() {
    const raw = String(state.encode.value || "").trim().replace(",", ".");
    if (raw === "") {
      return { ok: false, message: "Enter a resistance value first." };
    }

    const numeric = Number(raw);
    if (!Number.isFinite(numeric) || numeric <= 0) {
      return { ok: false, message: "Resistance must be a number greater than zero." };
    }

    const multiplierByUnit = {
      ohm: 1,
      k: 1e3,
      m: 1e6,
    };

    return {
      ok: true,
      ohms: numeric * multiplierByUnit[state.encode.unit],
    };
  }

  function formatResistance(ohms) {
    const absolute = Math.abs(ohms);
    if (absolute >= 1e6) {
      return `${trimZeros(ohms / 1e6)} MOhm`;
    }
    if (absolute >= 1e3) {
      return `${trimZeros(ohms / 1e3)} kOhm`;
    }
    if (absolute >= 1) {
      return `${trimZeros(ohms)} Ohm`;
    }
    return `${trimZeros(ohms)} Ohm`;
  }

  function trimZeros(value) {
    const fixed = Number(value).toFixed(6);
    return fixed.replace(/\.?0+$/, "");
  }

  function getDecodeBands() {
    if (state.bandCount === 4) {
      return [
        state.decode.sig1,
        state.decode.sig2,
        state.decode.multiplier,
        state.decode.tolerance,
      ];
    }

    return [
      state.decode.sig1,
      state.decode.sig2,
      state.decode.sig3,
      state.decode.multiplier,
      state.decode.tolerance,
    ];
  }

  function decodeResistance() {
    const bands = getDecodeBands();
    const digitCount = state.bandCount === 4 ? 2 : 3;
    const digitBands = bands.slice(0, digitCount);
    const multiplierBand = bands[digitCount];
    const toleranceBand = bands[digitCount + 1];

    const digits = digitBands.map((band) => COLOR_META[band].digit);
    if (digits.some((digit) => !Number.isInteger(digit))) {
      return { ok: false, message: "Significant bands must use colors from black to white." };
    }

    if (digits[0] === 0) {
      return { ok: false, message: "The first significant band cannot be black." };
    }

    const multiplierPower = COLOR_META[multiplierBand].multiplierPower;
    if (!Number.isInteger(multiplierPower)) {
      return { ok: false, message: "Choose a valid multiplier color." };
    }

    const significant = Number(digits.join(""));
    const ohms = significant * Math.pow(10, multiplierPower);
    const tolerance = COLOR_META[toleranceBand].tolerance || "unknown";

    return {
      ok: true,
      ohms,
      formatted: formatResistance(ohms),
      tolerance,
      label: `${formatResistance(ohms)} +/- ${tolerance}`,
    };
  }

  function encodeResistance() {
    const parsed = parseResistanceInput();
    if (!parsed.ok) {
      return parsed;
    }

    const digitCount = state.bandCount === 4 ? 2 : 3;
    const ohms = parsed.ohms;

    for (let power = -2; power <= 9; power += 1) {
      const scaled = ohms / Math.pow(10, power);
      if (scaled < Math.pow(10, digitCount - 1) || scaled >= Math.pow(10, digitCount)) {
        continue;
      }

      const rounded = Math.round(scaled);
      if (Math.abs(scaled - rounded) > 1e-9) {
        continue;
      }

      const digits = String(rounded).padStart(digitCount, "0").split("").map(Number);
      if (digits[0] === 0) {
        continue;
      }

      const digitColors = digits.map((digit) =>
        DIGIT_COLORS.find((key) => COLOR_META[key].digit === digit)
      );
      const multiplierColor = MULTIPLIER_COLORS.find(
        (key) => COLOR_META[key].multiplierPower === power
      );

      if (digitColors.some((color) => !color) || !multiplierColor) {
        continue;
      }

      const toleranceColor = state.encode.tolerance;
      const bands =
        state.bandCount === 4
          ? [digitColors[0], digitColors[1], multiplierColor, toleranceColor]
          : [digitColors[0], digitColors[1], digitColors[2], multiplierColor, toleranceColor];

      return {
        ok: true,
        ohms,
        formatted: formatResistance(ohms),
        tolerance: COLOR_META[toleranceColor].tolerance,
        bands,
      };
    }

    return {
      ok: false,
      message:
        "This value cannot be represented exactly with the selected 4-band or 5-band color code.",
    };
  }

  function renderBandStripe(colorKey, index) {
    const meta = COLOR_META[colorKey];
    const textColor = colorKey === "white" || colorKey === "yellow" || colorKey === "none" ? "#111827" : "#ffffff";
    return `
      <div class="erc-band erc-band--${index + 1}" style="--band:${meta.hex};--band-text:${textColor};">
        <span class="erc-band__label">${escapeHtml(meta.label)}</span>
      </div>
    `;
  }

  function renderResultCard() {
    const decodeResult = decodeResistance();
    const encodeResult = encodeResistance();
    const activeResult = state.mode === "decode" ? decodeResult : encodeResult;
    const bands = state.mode === "decode" ? getDecodeBands() : encodeResult.ok ? encodeResult.bands : getDecodeBands();

    return `
      <section class="erc-card erc-card--result">
        <div class="erc-card__header">
          <h3>Result</h3>
          <p>${state.mode === "decode" ? "Read the resistor from its colors." : "Find the color bands from the requested resistance."}</p>
        </div>
        <div class="erc-resistor">
          <div class="erc-resistor__wire"></div>
          <div class="erc-resistor__body">
            ${bands.map(renderBandStripe).join("")}
          </div>
          <div class="erc-resistor__wire"></div>
        </div>
        <div class="erc-result">
          ${
            activeResult.ok
              ? `<div class="erc-result__value">${escapeHtml(
                  state.mode === "decode"
                    ? activeResult.label
                    : `${activeResult.formatted} +/- ${activeResult.tolerance}`
                )}</div>`
              : `<div class="erc-result__error">${escapeHtml(activeResult.message)}</div>`
          }
          ${
            state.mode === "encode" && activeResult.ok
              ? `<div class="erc-band-list">${activeResult.bands
                  .map((band, index) => `<span>${index + 1}. ${escapeHtml(COLOR_META[band].label)}</span>`)
                  .join("")}</div>`
              : ""
          }
        </div>
      </section>
    `;
  }

  function renderDecodeControls() {
    const digitSuffix = (meta) =>
      Number.isInteger(meta.digit) ? ` (${meta.digit})` : "";
    const multiplierSuffix = (meta) =>
      Number.isInteger(meta.multiplierPower)
        ? ` (x10^${meta.multiplierPower})`
        : "";
    const toleranceSuffix = (meta) =>
      meta.tolerance ? ` (${meta.tolerance})` : "";

    return `
      <section class="erc-card">
        <div class="erc-card__header">
          <h3>Colors to resistance</h3>
          <p>Choose each band to decode the resistor.</p>
        </div>
        <div class="erc-grid">
          <label class="erc-field">
            <span>Band 1</span>
            <select data-action="set-decode-band" data-band="sig1">
              ${buildOptions(DIGIT_COLORS, state.decode.sig1, digitSuffix)}
            </select>
          </label>
          <label class="erc-field">
            <span>Band 2</span>
            <select data-action="set-decode-band" data-band="sig2">
              ${buildOptions(DIGIT_COLORS, state.decode.sig2, digitSuffix)}
            </select>
          </label>
          ${
            state.bandCount === 5
              ? `<label class="erc-field">
                  <span>Band 3</span>
                  <select data-action="set-decode-band" data-band="sig3">
                    ${buildOptions(DIGIT_COLORS, state.decode.sig3, digitSuffix)}
                  </select>
                </label>`
              : ""
          }
          <label class="erc-field">
            <span>${state.bandCount === 4 ? "Band 3" : "Band 4"} multiplier</span>
            <select data-action="set-decode-band" data-band="multiplier">
              ${buildOptions(MULTIPLIER_COLORS, state.decode.multiplier, multiplierSuffix)}
            </select>
          </label>
          <label class="erc-field">
            <span>${state.bandCount === 4 ? "Band 4" : "Band 5"} tolerance</span>
            <select data-action="set-decode-band" data-band="tolerance">
              ${buildOptions(TOLERANCE_COLORS, state.decode.tolerance, toleranceSuffix)}
            </select>
          </label>
        </div>
      </section>
    `;
  }

  function renderEncodeControls() {
    const toleranceSuffix = (meta) => (meta.tolerance ? ` (${meta.tolerance})` : "");

    return `
      <section class="erc-card">
        <div class="erc-card__header">
          <h3>Resistance to colors</h3>
          <p>Enter a value and the calculator will generate the matching band colors.</p>
        </div>
        <div class="erc-grid erc-grid--encode">
          <label class="erc-field">
            <span>Resistance value</span>
            <input type="number" min="0" step="any" value="${escapeHtml(state.encode.value)}" data-action="set-value">
          </label>
          <label class="erc-field">
            <span>Unit</span>
            <select data-action="set-unit">
              <option value="ohm"${state.encode.unit === "ohm" ? " selected" : ""}>Ohm</option>
              <option value="k"${state.encode.unit === "k" ? " selected" : ""}>kOhm</option>
              <option value="m"${state.encode.unit === "m" ? " selected" : ""}>MOhm</option>
            </select>
          </label>
          <label class="erc-field">
            <span>Tolerance</span>
            <select data-action="set-tolerance">
              ${buildOptions(TOLERANCE_COLORS, state.encode.tolerance, toleranceSuffix)}
            </select>
          </label>
        </div>
      </section>
    `;
  }

  function renderApp(root) {
    root.innerHTML = `
      <div class="erc-shell">
        <section class="erc-hero">
          <div>
            <p class="erc-eyebrow">ElecStudy tool</p>
            <h2>Resistor Color Calculator</h2>
            <p class="erc-copy">Switch between decoding resistor color bands and generating colors from a known resistance.</p>
          </div>
          <div class="erc-toolbar">
            <div class="erc-toggle" role="tablist" aria-label="Calculator mode">
              <button type="button" class="${state.mode === "decode" ? "is-active" : ""}" data-action="set-mode" data-mode="decode">Colors to resistance</button>
              <button type="button" class="${state.mode === "encode" ? "is-active" : ""}" data-action="set-mode" data-mode="encode">Resistance to colors</button>
            </div>
            <label class="erc-field erc-field--compact">
              <span>Band count</span>
              <select data-action="set-band-count">
                <option value="4"${state.bandCount === 4 ? " selected" : ""}>4 bands</option>
                <option value="5"${state.bandCount === 5 ? " selected" : ""}>5 bands</option>
              </select>
            </label>
          </div>
        </section>
        <div class="erc-layout">
          <div class="erc-layout__main">
            ${state.mode === "decode" ? renderDecodeControls() : renderEncodeControls()}
          </div>
          <div class="erc-layout__side">
            ${renderResultCard()}
          </div>
        </div>
      </div>
    `;
  }

  function attachEvents(root) {
    root.addEventListener("click", (event) => {
      const target = event.target.closest("[data-action='set-mode']");
      if (!target) {
        return;
      }

      state.mode = target.getAttribute("data-mode") || "decode";
      renderApp(root);
    });

    root.addEventListener("change", (event) => {
      const target = event.target;
      const action = target.getAttribute("data-action");

      if (!action) {
        return;
      }

      if (action === "set-band-count") {
        state.bandCount = Number(target.value) === 5 ? 5 : 4;
      }

      if (action === "set-decode-band") {
        const band = target.getAttribute("data-band");
        if (band) {
          state.decode[band] = target.value;
        }
      }

      if (action === "set-unit") {
        state.encode.unit = target.value;
      }

      if (action === "set-tolerance") {
        state.encode.tolerance = target.value;
      }

      renderApp(root);
    });

    root.addEventListener("input", (event) => {
      const target = event.target;
      if (target.getAttribute("data-action") !== "set-value") {
        return;
      }

      state.encode.value = target.value;
      renderApp(root);
    });
  }

  document.querySelectorAll("[data-resistor-calculator]").forEach((root) => {
    renderApp(root);
    attachEvents(root);
  });
})();
