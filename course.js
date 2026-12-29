/* ElecStudy — Reusable Course Subpage Catalog Renderer */

(async function initCourseCatalog() {
  const root = document.getElementById("course-root");
  if (!root) return;

  const dataUrl = root.dataset.course || "course.json";

  const ICONS = {
    lesson: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="12" rx="2"/><path d="M8 20h8M12 16v4"/></svg>',
    video: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="6" width="13" height="12" rx="2"/><path d="M16 10l5-3v10l-5-3z"/></svg>',
    practice: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 11l3 3L22 4"/><path d="M21 12v7a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11"/></svg>',
    pdf: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/><path d="M14 2v6h6M8 13h8M8 17h5"/></svg>',
    solution: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M8.5 12.5l2.5 2.5 5-5.5"/></svg>',
    lab: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 3h6M10 3v6l-5 9a2 2 0 0 0 1.7 3h10.6a2 2 0 0 0 1.7-3l-5-9V3"/></svg>',
    code: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M8 8l-5 4 5 4M16 8l5 4-5 4M13.5 5l-3 14"/></svg>',
    archive: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="4" rx="1"/><path d="M5 8v11a1 1 0 0 0 1 1h12a1 1 0 0 0 1-1V8M10 12h4"/></svg>',
    doc: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/><path d="M14 2v6h6M8 13h8M8 17h8M8 9h2"/></svg>',
    link: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M10 13a5 5 0 0 0 7.5.5l3-3a5 5 0 0 0-7-7l-1.7 1.7"/><path d="M14 11a5 5 0 0 0-7.5-.5l-3 3a5 5 0 0 0 7 7l1.7-1.7"/></svg>'
  };

  const CHAPTER_ICONS = {
    0: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M13 2L4.5 13.5H12L11 22L19.5 10.5H12L13 2Z"/></svg>',
    1: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M2 12h6M16 12h6"/><path d="M8 6v12"/><path d="M12 9v6" stroke-width="2.6"/><path d="M16 6v12"/><path d="M4.5 8.5h2M5.5 7.5v2"/></svg>',
    2: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M2 12h3l1.5-4 3 8 3-8 3 8 1.5-4H22"/></svg>',
    3: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="5" cy="12" r="2.2"/><circle cx="19" cy="12" r="2.2"/><circle cx="12" cy="5" r="2.2"/><circle cx="12" cy="19" r="2.2"/><path d="M6.8 10.5L10.5 6.8M13.5 6.8l3.7 3.7M6.8 13.5l3.7 3.7M13.5 17.2l3.7-3.7M7.2 12h9.6"/></svg>',
    4: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M2 12h7.5M14.5 12H22"/><path d="M9.5 5v14M14.5 5v14"/><path d="M4.5 8h2M5.5 7v2M17.5 8h2"/></svg>',
    5: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M2 14h2.5a2.5 2.5 0 0 1 5 0 2.5 2.5 0 0 1 5 0 2.5 2.5 0 0 1 5 0H22"/><path d="M5 7h14M16 4.5L19 7l-3 2.5"/></svg>',
    6: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 19h16M5 20V4"/><path d="M5 19L17 7"/><path d="M12.5 7H17v4.5"/><path d="M9.5 19a4.5 4.5 0 0 0-1.3-3.2"/></svg>',
    7: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M6.5 12c1.4-4 4.1-4 5.5 0s4.1 4 5.5 0"/></svg>',
    8: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 19h16V6L4 19Z"/><path d="M16.5 19v-3.5H20"/><path d="M8.5 19a4.5 4.5 0 0 0-1.1-2.9"/></svg>',
    9: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 19h18"/><path d="M4 18c4 0 5.5-13 8-13s4 13 8 13"/><path d="M12 5v14" stroke-dasharray="2 2.5"/></svg>',
    10: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="13" r="8"/><path d="M12 13l3.8-3.8"/><circle cx="12" cy="13" r="1.2" fill="currentColor"/><path d="M8 10.5a5 5 0 0 1 8 0"/></svg>',
    11: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 19h16M4 19V5"/><path d="M4 19C6.5 9.5 11.5 7 20 6.8"/><path d="M4 6.8h16" stroke-dasharray="2.5 2.5"/></svg>',
    12: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 8h6M15 8h6"/><circle cx="9.5" cy="8" r="1.3"/><circle cx="14.5" cy="8" r="1.3"/><path d="M3 16h18"/><circle cx="12" cy="16" r="1.6" fill="currentColor"/></svg>',
    13: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M7 4H4v16h3M17 4h3v16h-3"/><circle cx="9.5" cy="9" r="1.2" fill="currentColor"/><circle cx="14.5" cy="9" r="1.2" fill="currentColor"/><circle cx="9.5" cy="15" r="1.2" fill="currentColor"/><circle cx="14.5" cy="15" r="1.2" fill="currentColor"/></svg>',
    14: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="1.4" fill="currentColor"/><path d="M12 12V3.5M9.8 5.8L12 3.5l2.2 2.3"/><path d="M12 12l7.2 4.5M19.4 13.7l-.2 2.8-2.8-.2"/><path d="M12 12l-7.2 4.5M4.6 13.7l.2 2.8 2.8-.2"/></svg>',
    15: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="6.5" y="5" width="11" height="14" rx="2"/><path d="M2.5 8.5h4M2.5 15.5h4M17.5 8.5h4M17.5 15.5h4"/><path d="M9.5 12h5M12.5 10l2 2-2 2"/></svg>'
  };

  const el = (tag, props = {}, children = []) => {
    const node = document.createElement(tag);
    for (const [k, v] of Object.entries(props)) {
      if (v === null || v === undefined || v === false) continue;
      if (k === "className") node.className = v;
      else if (k === "innerHTML") node.innerHTML = v;
      else if (k.startsWith("on") && typeof v === "function") node.addEventListener(k.slice(2).toLowerCase(), v);
      else node.setAttribute(k, v === true ? "" : String(v));
    }
    for (const child of [].concat(children)) {
      if (child === null || child === undefined || child === false) continue;
      node.append(typeof child === "string" ? document.createTextNode(child) : child);
    }
    return node;
  };

  const makeTileBtn = (item) => {
    const kind = item.kind || "lesson";
    const cls = ["subpage-btn", kind !== "lesson" ? kind : "", item.full ? "full" : "", !item.url ? "pending" : ""]
      .filter(Boolean)
      .join(" ");
    const icon = el("span", { className: "subpage-icon", innerHTML: ICONS[kind] || ICONS.lesson });
    let displayLabel = item.label;
    if (item.url && typeof displayLabel === "string") {
      const m = item.url.match(/id=(sol\d+)/);
      if (m && lessonCounts[m[1]] !== undefined) {
        displayLabel = /\(\d+\)/.test(displayLabel)
          ? displayLabel.replace(/\(\d+\)/, `(${lessonCounts[m[1]]})`)
          : `${displayLabel} (${lessonCounts[m[1]]})`;
      }
    }
    const label = el("span", {}, displayLabel);
    if (item.url) {
      const openNew = /^https?:\/\//i.test(item.url) || /\.(pdf|pptx?|docx?|xlsx?|rar|zip|ms14|ino|py|c|h|lib|md|json|txt|uvproj|uvopt|hex|lst|exe)(\?|#|$)/i.test(item.url);
      return el(
        "a",
        {
          className: cls,
          href: item.url,
          target: openNew ? "_blank" : null,
          rel: openNew ? "noopener" : null
        },
        [icon, label]
      );
    }
    return el("span", { className: cls, title: "חומר חסר — יתווסף בהמשך" }, [icon, label]);
  };

  let course;
  let lessonCounts = {};
  try {
    const lessonsUrl = root.dataset.lessons || "lessons.json";
    const [res, lRes] = await Promise.all([
      fetch(dataUrl),
      root.dataset.lessons ? fetch(lessonsUrl).catch(() => null) : Promise.resolve(null)
    ]);
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    course = await res.json();
    if (lRes && lRes.ok) {
      const lData = await lRes.json();
      (lData.items || []).forEach((it) => {
        if (it.id && Array.isArray(it.questions) && it.questions.length) {
          lessonCounts[it.id] = it.questions.length;
        }
      });
    }
  } catch (err) {
    root.replaceChildren(
      el("div", { className: "course-error", role: "alert" }, `לא ניתן לטעון את נתוני הקורס (${err.message}).`)
    );
    return;
  }

  if (course.title) {
    document.title = `${course.title} | ElecStudy`;
  }

  /* Build sections dynamically from course.json */
  const sections = [];

  if (Array.isArray(course.chapters) && course.chapters.length) {
    sections.push({
      id: "chapters",
      label: course.chaptersTabLabel || "פרקי לימוד",
      count: course.chapters.length,
      render: (goTab) => renderChaptersCatalog(course, goTab)
    });
  }

  if (Array.isArray(course.labs) && course.labs.length) {
    sections.push({
      id: "labs",
      label: course.labsTabLabel || "מעבדות",
      count: course.labs.length,
      render: (goTab) => renderLabsCatalog(course, goTab)
    });
  }

  const hasFormulaPages = course.formulas && Array.isArray(course.formulas.pages) && course.formulas.pages.length;
  const hasOfficialDocs = Array.isArray(course.officialDocs) && course.officialDocs.length;
  if (hasFormulaPages || hasOfficialDocs) {
    const documentUrls = new Set(
      (course.officialDocs || [])
        .map((doc) => doc.url)
        .filter((url) => typeof url === "string" && url)
    );
    if (course.formulas && course.formulas.pdfUrl) {
      documentUrls.add(course.formulas.pdfUrl);
    }
    sections.push({
      id: "formulas",
      label: course.docsTabLabel || (hasFormulaPages ? "נוסחאון ומסמכים" : "מסמכים ותכניות לימוד"),
      count: documentUrls.size,
      render: (goTab) => renderDocsAndFormulas(course, goTab)
    });
  }

  /* Optional raw HTML snippet blocks (rendered only from data provided in course.json) */
  if (Array.isArray(course.htmlBlocks) && course.htmlBlocks.length) {
    sections.push({
      id: "extra",
      label: course.extraTabLabel || "חומר נוסף",
      count: course.htmlBlocks.length,
      render: () => [
        ...course.htmlBlocks.map((blk) =>
          el("section", { className: "section-card html-block-card" }, [
            blk.title ? el("div", { className: "section-card-head" }, [el("h3", {}, blk.title)]) : null,
            el("div", { className: "section-card-body" }, [
              blk.lead ? el("p", { className: "section-lead" }, blk.lead) : null,
              blk.html ? el("div", { className: "html-block-body", innerHTML: blk.html }) : null,
              Array.isArray(blk.items) && blk.items.length
                ? el("div", { className: "docs-row" }, blk.items.map((it) => makeTileBtn({ ...it, kind: it.kind || "pdf" })))
                : null
            ])
          ])
        )
      ]
    });
  }

  if (course.exams && Array.isArray(course.exams.items) && course.exams.items.length) {
    sections.push({
      id: "exams",
      label: course.exams.tabLabel || "בחינות גמר",
      count: course.exams.items.length,
      render: () => renderExamsCatalog(course.exams)
    });
  }

  if (Array.isArray(course.extraExams)) {
    course.extraExams.forEach((ex, i) => {
      if (!ex || !ex.tabLabel) return;
      const items = Array.isArray(ex.items) ? ex.items : [];
      sections.push({
        id: ex.id || `exams-extra-${i + 1}`,
        label: ex.tabLabel,
        count: items.length,
        render: () => renderExamsCatalog(ex)
      });
    });
  }

  const tabButtons = [];
  const tabPanels = [];

  const activateTab = (id, { focus = false, updateHash = false } = {}) => {
    sections.forEach((sec, idx) => {
      const active = sec.id === id;
      const btn = tabButtons[idx];
      const panel = tabPanels[idx];
      btn.setAttribute("aria-selected", active ? "true" : "false");
      btn.tabIndex = active ? 0 : -1;
      if (active) {
        panel.removeAttribute("hidden");
        if (focus) btn.focus();
        btn.scrollIntoView({ block: "nearest", inline: "nearest" });
      } else {
        panel.hidden = "until-found";
      }
    });
    if (updateHash && history.replaceState) {
      history.replaceState(null, "", `#${id}`);
    }
  };

  /* Compact Course Bar (breadcrumbs + title + meta + tablist) */
  const tablist = el("div", {
    className: "tablist",
    role: "tablist",
    "aria-label": "מדורי הקורס"
  });

  const panelsWrap = el("div", { className: "course-panels" });

  sections.forEach((sec, idx) => {
    const tabId = `tab-${sec.id}`;
    const btn = el(
      "button",
      {
        type: "button",
        id: tabId,
        role: "tab",
        "aria-selected": idx === 0 ? "true" : "false",
        tabindex: idx === 0 ? "0" : "-1",
        onClick: () => activateTab(sec.id, { updateHash: true })
      },
      [sec.label, el("span", { className: "tab-count" }, String(sec.count))]
    );

    const panel = el(
      "div",
      {
        id: `panel-${sec.id}`,
        role: "tabpanel",
        "aria-labelledby": tabId
      },
      el("div", { className: "panel-body" }, sec.render(activateTab))
    );

    if (idx !== 0) {
      panel.hidden = "until-found";
    }

    panel.addEventListener("beforematch", () => activateTab(sec.id));

    tabButtons.push(btn);
    tabPanels.push(panel);
    tablist.append(btn);
    panelsWrap.append(panel);
  });

  tablist.addEventListener("keydown", (e) => {
    const currentIdx = tabButtons.indexOf(document.activeElement);
    if (currentIdx === -1) return;
    const isRtl = getComputedStyle(tablist).direction === "rtl";
    let nextIdx = null;
    if (e.key === "ArrowRight") nextIdx = isRtl ? currentIdx - 1 : currentIdx + 1;
    else if (e.key === "ArrowLeft") nextIdx = isRtl ? currentIdx + 1 : currentIdx - 1;
    else if (e.key === "Home") nextIdx = 0;
    else if (e.key === "End") nextIdx = tabButtons.length - 1;

    if (nextIdx !== null) {
      e.preventDefault();
      const wrapped = (nextIdx + tabButtons.length) % tabButtons.length;
      activateTab(sections[wrapped].id, { focus: true, updateHash: true });
    }
  });

  const searchInput = el("input", {
    type: "search",
    className: "course-search-input",
    placeholder: "חיפוש בתוך הלשונית הפעילה…",
    "aria-label": "חיפוש בתוכן הקורס"
  });
  const searchStatus = el("span", { className: "course-search-status", "aria-live": "polite" });

  const applySearch = () => {
    const q = searchInput.value.trim().toLowerCase();
    const activePanel = panelsWrap.querySelector('[role="tabpanel"]:not([hidden])');
    if (!activePanel) return;
    const cards = Array.from(activePanel.querySelectorAll(".topic-card, .exam-card, .formula-card, .doc-link, .proj-card, .book-card, .link-card, .html-block-card"));
    if (!q) {
      cards.forEach((c) => { c.style.display = ""; });
      searchStatus.textContent = "";
      return;
    }
    let shown = 0;
    cards.forEach((c) => {
      const hit = c.textContent.toLowerCase().includes(q);
      c.style.display = hit ? "" : "none";
      if (hit) shown += 1;
    });
    searchStatus.textContent = shown ? `נמצאו ${shown} התאמות` : "לא נמצאו התאמות בלשונית זו";
  };
  searchInput.addEventListener("input", applySearch);

  const hasPending = (course.chapters || []).some((ch) =>
    (ch.items || []).some((it) => !it.url)
  );

  const courseBar = el("section", { className: "course-bar", "aria-label": course.title }, [
    el("div", { className: "course-bar-top" }, [
      el("nav", { className: "breadcrumbs", "aria-label": "מיקום באתר" }, [
        el("a", { href: "../../" }, "ראשי"),
        el("span", { className: "sep", "aria-hidden": "true" }, "/"),
        course.groupName ? el("span", {}, course.groupName) : null,
        course.groupName ? el("span", { className: "sep", "aria-hidden": "true" }, "/") : null,
        el("span", { "aria-current": "page" }, course.title)
      ]),
      el(
        "div",
        { className: "course-meta" },
        [
          ...(course.meta || []).map((m) =>
            el("span", { className: `meta-pill${m.accent ? " accent" : ""}` }, m.label)
          ),
          hasPending ? el("span", { className: "legend-pending" }, "חסר / להשלמה") : null
        ]
      )
    ]),
    el("div", { className: "course-bar-head" }, [
      el("h2", {}, course.title),
      course.subtitle ? el("p", { className: "course-subtitle" }, course.subtitle) : null
    ]),
    el("div", { className: "course-search-row" }, [searchInput, searchStatus]),
    tablist
  ]);

  tablist.addEventListener("click", () => {
    if (searchInput.value.trim()) applySearch();
  });

  root.replaceChildren(courseBar, panelsWrap);

  const hashId = location.hash.replace(/^#/, "");
  if (hashId && sections.some((section) => section.id === hashId)) {
    activateTab(hashId);
  }
  window.addEventListener("hashchange", () => {
    const nextHashId = location.hash.replace(/^#/, "");
    if (sections.some((section) => section.id === nextHashId)) {
      activateTab(nextHashId);
    }
  });

  /* ---- Catalog Renderers ---- */
  function renderChaptersCatalog(data, goTab) {
    const leadCard =
      data.chaptersLead || data.chaptersBooklet
        ? el("section", { className: "section-card" }, [
            el("div", { className: "section-card-head" }, [
              el("h3", {}, data.chaptersLeadTitle || "מדריך הקורס"),
              data.chaptersBooklet
                ? makeTileBtn({ label: data.chaptersBooklet.label, url: data.chaptersBooklet.url, kind: data.chaptersBooklet.kind || "pdf" })
                : null
            ]),
            data.chaptersLead
              ? el("div", { className: "section-card-body" }, [el("p", { className: "section-lead" }, data.chaptersLead)])
              : null
          ])
        : null;

    const grid = el(
      "div",
      { className: "topic-catalog" },
      data.chapters.map((ch) => {
        const crossChips = [];
        if (ch.formulaPages) {
          crossChips.push(
            el(
              "button",
              { type: "button", className: "cross-chip", onClick: () => goTab("formulas", { updateHash: true }) },
              `נוסחאון: ${ch.formulaPages}`
            )
          );
        }
        if (ch.relatedLabs) {
          const relatedLabsParts = ch.relatedLabs
            .split(/(\d+[–-]\d+)/)
            .filter(Boolean)
            .map((part) => (/^\d+[–-]\d+$/.test(part) ? el("bdi", { dir: "ltr" }, part) : part));
          crossChips.push(
            el(
              "button",
              { type: "button", className: "cross-chip", onClick: () => goTab("labs", { updateHash: true }) },
              ["מעבדה: ", ...relatedLabsParts]
            )
          );
        }

        const allItems = ch.items || [];
        const regularItems = allItems.filter((it) => (it.kind || "lesson") !== "video");
        const videoItems = allItems.filter((it) => it.kind === "video");
        const videoCount = videoItems.reduce((total, item) => {
          const count = (item.label || "").match(/\((\d+)\)/);
          return total + (count ? Number(count[1]) : 0);
        }, 0);
        const videoHeading = videoCount
          ? `סרטוני הסבר (${videoCount})`
          : videoItems.length === 1
            ? videoItems[0].label || "סרטוני הסבר"
            : "סרטוני הסבר";

        const subpages = el(
          "div",
          { className: "subpage-grid" },
          regularItems.map(makeTileBtn)
        );

        const makeVideoThumbCard = (v) => {
          const rawLabel = v.label || "וידאו הסבר";
          const isPractice = /תרגול/.test(rawLabel);
          const cleanTitle = rawLabel
            .replace(/^וידאו\s+(תיאוריה|תרגול)\s*[—–-]\s*/i, "")
            .trim();
          const badgeText = v.duration || (isPractice ? "וידאו תרגול" : "וידאו תיאוריה");
          const circuitSvg =
            '<svg class="video-thumb-bg" viewBox="0 0 240 135" aria-hidden="true" xmlns="http://www.w3.org/2000/svg">' +
            '<defs><pattern id="vg" width="24" height="24" patternUnits="userSpaceOnUse"><path d="M24 0H0V24" fill="none" stroke="#e4e8f0" stroke-width="0.7"/></pattern></defs>' +
            '<rect width="240" height="135" fill="url(#vg)"/>' +
            '<g fill="none" stroke="#364152" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" opacity="0.58">' +
            '<path d="M24 68h32l6-12 10 24 10-24 10 24 6-12h28"/>' +
            '<path d="M126 68h26M152 48v40M162 48v40M162 68h54"/>' +
            '<circle cx="24" cy="68" r="3" fill="#fff"/><circle cx="216" cy="68" r="3" fill="#fff"/>' +
            '<path d="M40 104c18-24 36-24 54 0s36 24 54 0 36-24 54 0" stroke="#7533a3" stroke-width="1.4" opacity="0.55"/>' +
            '</g></svg>';
          return el(
            "a",
            {
              className: `video-thumb-card${isPractice ? " is-practice" : ""}`,
              href: v.url,
              target: "_blank",
              rel: "noopener"
            },
            [
              el("div", { className: "video-thumb-box" }, [
                el("div", { className: "video-thumb-art", innerHTML: circuitSvg }),
                el("span", { className: "video-thumb-play", "aria-hidden": "true" }, "▶"),
                el("span", { className: "video-thumb-badge" }, badgeText)
              ]),
              el("span", { className: "video-thumb-title" }, cleanTitle)
            ]
          );
        };

        const videoSection = videoItems.length
          ? el("div", { className: "video-thumb-section" }, [
              el("div", { className: "video-thumb-heading" }, videoHeading),
              el("div", { className: "video-thumb-grid" }, videoItems.map(makeVideoThumbCard))
            ])
          : null;

        const syllabusFold =
          ch.subtopics && ch.subtopics.length
            ? el("details", { className: "syllabus-fold" }, [
                el("summary", {}, `סעיפי סילבוס (${ch.subtopics.length})`),
                el("ol", { className: "syllabus-list" }, ch.subtopics.map((st) => el("li", {}, st)))
              ])
            : null;

        const badges = [];
        if (ch.track) badges.push(el("span", { className: "topic-badge track" }, ch.track));
        if (ch.hours) badges.push(el("span", { className: "topic-badge" }, `${ch.hours} שעות`));
        else if (ch.badge) badges.push(el("span", { className: "topic-badge" }, ch.badge));

        const cardCls = [
          "topic-card",
          "topic-card-fold",
          ch.fullWidth ? "full-span" : "",
          ch.track ? "track-electrical" : ""
        ].filter(Boolean).join(" ");

        const chIconSvg = ch.iconSvg || CHAPTER_ICONS[ch.icon !== undefined ? ch.icon : ch.number] || CHAPTER_ICONS[0];

        return el("details", { className: cardCls }, [
          el("summary", { className: "topic-card-head" }, [
            el("span", { className: "topic-head-title" }, [
              el("span", { className: "topic-chevron", "aria-hidden": "true" }, "⌄"),
              el("span", { className: "topic-icon", innerHTML: chIconSvg }),
              el("h3", {}, `${ch.number}. ${ch.title}`)
            ]),
            badges.length ? el("div", { className: "topic-badges" }, badges) : null
          ]),
          el("div", { className: "topic-card-body" }, [
            subpages,
            videoSection,
            crossChips.length ? el("div", { className: "card-cross-row" }, crossChips) : null,
            syllabusFold
          ])
        ]);
      })
    );

    return [leadCard, grid];
  }

  function renderLabsCatalog(data, goTab) {
    const intro =
      data.labsLead || data.labsBooklet
        ? el("section", { className: "section-card" }, [
            el("div", { className: "section-card-head" }, [
              el("h3", {}, data.labsTitle || "מעבדה במבוא להנדסת חשמל (11.9011)"),
              data.labsBooklet
                ? makeTileBtn({ label: data.labsBooklet.label, url: data.labsBooklet.url, kind: "pdf" })
                : null
            ]),
            data.labsLead
              ? el("div", { className: "section-card-body" }, [el("p", { className: "section-lead" }, data.labsLead)])
              : null
          ])
        : null;

    const grid = el(
      "div",
      { className: "topic-catalog" },
      data.labs.map((lab) =>
        el("article", { className: "topic-card" }, [
          el("div", { className: "topic-card-head" }, [
            el("h3", {}, lab.title),
            lab.chapterRef
              ? el(
                  "button",
                  { type: "button", className: "cross-chip", onClick: () => goTab("chapters", { updateHash: true }) },
                  lab.chapterRef
                )
              : null
          ]),
          el("div", { className: "topic-card-body" }, [
            el("div", { className: "subpage-grid" }, (lab.items || []).map(makeTileBtn)),
            lab.tasks && lab.tasks.length
              ? el("details", { className: "syllabus-fold" }, [
                  el("summary", {}, `מטרות הניסוי (${lab.tasks.length})`),
                  el("ul", { className: "syllabus-list" }, lab.tasks.map((t) => el("li", {}, t)))
                ])
              : null
          ])
        ])
      )
    );

    return [intro, grid];
  }

  function renderDocsAndFormulas(data, goTab) {
    const documents = [...(data.officialDocs || [])];
    if (data.formulas && data.formulas.pdfUrl) {
      documents.splice(Math.min(1, documents.length), 0, {
        label: data.formulas.pdfLabel || "פתיחת הנוסחאון (PDF)",
        url: data.formulas.pdfUrl,
        kind: "pdf"
      });
    }
    const docsCard =
      documents.length
        ? el("section", { className: "section-card" }, [
            el("div", { className: "section-card-head" }, [el("h3", {}, data.officialDocsTitle || "מסמכי משרד החינוך הרשמיים")]),
            el("div", { className: "section-card-body" }, [
              el(
                "div",
                { className: "docs-row" },
                documents.map((doc) =>
                  makeTileBtn({
                    label: doc.label,
                    url: doc.url,
                    kind: doc.kind || (doc.primary ? "pdf" : "lesson"),
                    full: doc.full
                  })
                )
              )
            ])
          ])
        : null;

    const f = data.formulas;
    const formulasCard = f && Array.isArray(f.pages) && f.pages.length ? el("section", { className: "section-card" }, [
      el("div", { className: "section-card-head" }, [
        el("h3", {}, f.title || "מיפוי נוסחאון 711001 לפי עמודים"),
      ]),
      el("div", { className: "section-card-body" }, [
        f.lead ? el("p", { className: "section-lead" }, f.lead) : null,
        f.showPageCards === false ? null : el(
          "div",
          { className: "formula-grid" },
          f.pages.map((p) =>
            el("article", { className: "formula-card" }, [
              el("span", { className: "formula-page" }, `עמוד ${p.page}`),
              el("h4", {}, p.title),
              el("p", {}, p.summary),
              p.chapterRef
                ? el(
                    "button",
                    { type: "button", className: "cross-chip", onClick: () => goTab("chapters", { updateHash: true }) },
                    p.chapterRef
                  )
                : null
            ])
          )
        )
      ])
    ]) : null;

    return [docsCard, formulasCard];
  }

  function renderExamsCatalog(exams) {
    const card = el("section", { className: "section-card" }, [
      el("div", { className: "section-card-head" }, [
        el("h3", {}, exams.heading || exams.title || "מאגר בחינות גמר לפי שנים")
      ]),
      el("div", { className: "section-card-body" }, [
        exams.lead ? el("p", { className: "section-lead" }, exams.lead) : null,
        (exams.items && exams.items.length)
          ? el(
              "div",
              { className: "exams-grid" },
              exams.items.map((item) =>
                el("article", { className: "exam-card" }, [
                  el("div", { className: "exam-card-top" }, [
                    el("span", { className: "exam-year" }, String(item.year)),
                    item.session ? el("span", { className: "exam-session" }, item.session) : null
                  ]),
                  el("div", { className: "exam-actions" }, [
                    makeTileBtn({ label: `שאלון ${item.code || exams.code || ""} (PDF)`, url: item.pdfUrl || item.examUrl, kind: "pdf", full: true }),
                    makeTileBtn({
                      label: item.solutionUrl ? "פתרון והדרכה" : "פתרון (יתווסף)",
                      url: item.solutionUrl || null,
                      kind: "practice",
                      full: true
                    })
                  ])
                ])
              )
            )
          : (exams.emptyNotice ? el("p", { className: "section-lead" }, exams.emptyNotice) : null)
      ])
    ]);

    return [card];
  }
})();
