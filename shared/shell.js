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
      `<a class="brand" dir="ltr" href="${base}"><img src="${base}${s.brandIcon}" alt="" width="48" height="48">${s.brandTitle}</a>`
    );
    parts.push(
      `<a class="featured" href="${s.featured.href}"><i aria-hidden="true">${s.featured.icon}</i><strong dir="ltr">${s.featured.title}</strong><span>${s.featured.subtitle}</span></a>`
    );

    for (const g of s.groups) {
      const linksHtml = g.links
        .map((l) => `<a href="${l.href}">${l.label}<span aria-hidden="true">‹</span></a>`)
        .join("");
      parts.push(
        `<details class="side-group"><summary><span class="side-icon" aria-hidden="true">${g.icon}</span>${g.title}</summary>${linksHtml}</details>`
      );
    }

    const ytHtml = s.youtube.links
      .map((l) => {
        const inner = l.bidi ? `<bdi>${l.label}</bdi>` : l.label;
        return `<a href="${l.href}">${inner}<span aria-hidden="true">‹</span></a>`;
      })
      .join("");
    parts.push(
      `<details class="side-group"><summary class="youtube"><span aria-hidden="true">▶</span>${s.youtube.title} <b aria-hidden="true">⌄</b></summary>${ytHtml}</details>`
    );

    parts.push(`<span class="button paypal" aria-disabled="true">תרומה דרך <bdi>PayPal</bdi></span>`);
    aside.innerHTML = parts.join("");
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
