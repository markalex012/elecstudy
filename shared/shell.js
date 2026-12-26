/* ElecStudy.org — Reusable Global Shell (DF-001 Sidebar + CS-001 Footer) */
(function () {
  "use strict";

  const cfg = window.ELECSTUDY_CONFIG;
  if (!cfg) return;

  function renderSidebar(aside) {
    const base = aside.getAttribute("data-base-path") || "./";
    const s = cfg.sidebar;
    const parts = [];

    parts.push(
      `<div class="sidebar-head">` +
      `<a class="brand" dir="ltr" href="${base}"><img src="${base}${s.brandIcon}" alt="" width="48" height="48">${s.brandTitle}</a>` +
      `<button type="button" class="sidebar-toggle" aria-label="כווץ או הרחב תפריט צד" title="כווץ / הרחב תפריט צד">»</button>` +
      `</div>`
    );
    const renderIcon = (item) =>
      item.iconImg
        ? `<img class="side-icon-img" src="${base}${item.iconImg}" alt="" width="34" height="34">`
        : `<span class="side-icon" aria-hidden="true">${item.icon || ""}</span>`;

    if (s.featured) {
      parts.push(
        `<a class="featured" href="${s.featured.href}"><i aria-hidden="true">${s.featured.icon}</i><strong dir="ltr">${s.featured.title}</strong><span>${s.featured.subtitle}</span></a>`
      );
    }

    const resolveHref = (raw) =>
      raw === "./"
        ? base
        : /^(https?:\/\/|#|mailto:)/i.test(raw)
          ? raw
          : `${base}${raw}`;

    for (const d of (s.directLinks || [])) {
      const titleHtml = d.bidi ? `<bdi>${d.title}</bdi>` : d.title;
      const href = resolveHref(d.href);
      parts.push(
        `<a class="side-direct-link" href="${href}">${renderIcon(d)}<span class="side-link-label">${titleHtml}</span></a>`
      );
    }

    for (const g of (s.groups || [])) {
      const linksHtml = g.links
        .map((l) => {
          const href = resolveHref(l.href);
          return `<a href="${href}">${l.label}<span aria-hidden="true">‹</span></a>`;
        })
        .join("");
      const titleHtml = g.bidi ? `<bdi>${g.title}</bdi>` : g.title;
      parts.push(
        `<details class="side-group"><summary>${renderIcon(g)}<span class="side-link-label">${titleHtml}</span><b class="side-caret" aria-hidden="true">⌄</b></summary>${linksHtml}</details>`
      );
    }

    const ytHtml = s.youtube.links
      .map((l) => {
        const inner = l.bidi ? `<bdi>${l.label}</bdi>` : l.label;
        return `<a href="${l.href}">${inner}<span aria-hidden="true">‹</span></a>`;
      })
      .join("");
    parts.push(
      `<details class="side-group"><summary class="youtube-summary">${renderIcon(s.youtube)}<span class="side-link-label"><bdi>${s.youtube.title}</bdi></span><b class="side-caret" aria-hidden="true">⌄</b></summary>${ytHtml}</details>`
    );

    parts.push(`<span class="button paypal" aria-disabled="true">תרומה דרך <bdi>PayPal</bdi></span>`);
    if (cfg.counterUrl) {
      parts.push(
        `<div class="side-counter" aria-label="סטטיסטיקת כניסות לאתר">` +
        `<div class="side-counter-cell"><span class="side-counter-num" data-counter="total">—</span><span class="side-counter-lbl">סה״כ כניסות</span></div>` +
        `<div class="side-counter-div" aria-hidden="true"></div>` +
        `<div class="side-counter-cell"><span class="side-counter-num" data-counter="today">—</span><span class="side-counter-lbl">היום</span></div>` +
        `</div>`
      );
    }
    aside.innerHTML = parts.join("");

    if (cfg.counterUrl) {
      const baseApi = cfg.counterUrl.replace(/\/+$/, "");
      let endpoint = "/hit";
      try {
        if (sessionStorage.getItem("elecstudy_counted") === "1") {
          endpoint = "/stats";
        } else {
          sessionStorage.setItem("elecstudy_counted", "1");
        }
      } catch (_) {}
      fetch(baseApi + endpoint, { method: "GET", mode: "cors", cache: "no-store" })
        .then((r) => (r.ok ? r.json() : null))
        .then((data) => {
          if (!data) return;
          const fmt = (n) => Number(n || 0).toLocaleString("he-IL");
          const elTot = aside.querySelector('[data-counter="total"]');
          const elDay = aside.querySelector('[data-counter="today"]');
          if (elTot) elTot.textContent = fmt(data.total);
          if (elDay) elDay.textContent = fmt(data.today);
        })
        .catch(() => {});
    }

    const layout = aside.closest(".layout");
    const toggleBtn = aside.querySelector(".sidebar-toggle");
    if (layout && toggleBtn) {
      const STORAGE_KEY = "elecstudy_sidebar_collapsed";
      const applyState = (collapsed) => {
        layout.classList.toggle("sidebar-collapsed", collapsed);
        toggleBtn.setAttribute("aria-expanded", collapsed ? "false" : "true");
        toggleBtn.textContent = collapsed ? "«" : "»";
      };
      try {
        applyState(localStorage.getItem(STORAGE_KEY) === "1");
      } catch (_) {
        applyState(false);
      }
      toggleBtn.addEventListener("click", () => {
        const next = !layout.classList.contains("sidebar-collapsed");
        applyState(next);
        try { localStorage.setItem(STORAGE_KEY, next ? "1" : "0"); } catch (_) {}
      });
    }
  }

  function renderFooter() {
    if (document.querySelector("footer.site-footer")) return;
    const c = cfg.copyright;
    const footer = document.createElement("footer");
    footer.className = "site-footer";
    footer.setAttribute("dir", "ltr");
    footer.setAttribute("lang", "en");
    footer.setAttribute("role", "contentinfo");
    footer.innerHTML =
      `<p class="site-footer-text">` +
      `Copyright © ${c.year} ${c.siteName} – ${c.brand} ${c.author} ` +
      `<a href="${c.emailHref}">${c.email}</a> ` +
      `<a href="${c.whatsappHref}" target="_blank" rel="noopener">WhatsApp ${c.whatsappDisplay}</a>` +
      `</p>`;
    document.body.appendChild(footer);
  }

  function init() {
    const aside = document.querySelector("aside[data-shell-sidebar]");
    if (aside) renderSidebar(aside);
    renderFooter();
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
