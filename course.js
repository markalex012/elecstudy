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

  const isElectricityPilot = document.body.classList.contains("electricity-course");
  const isPilotAdmin = isElectricityPilot && new URLSearchParams(window.location.search).get("admin") === "1";
  const isMissingMaterial = (item) =>
    !item || !item.url || item.kind === "missing" || item.status === "missing" || item.status === "absent";
  const pilotSearchEntries = [];
  const videoSearchItemsByUrl = new Map();
  let pilotSearchSequence = 0;
  const pilotIconFiles = {
    lesson: "icon-lesson.webp",
    summary: "icon-summary.webp",
    presentation: "icon-presentation.webp",
    practice: "icon-practice.webp",
    solution: "icon-solution.webp",
    lab: "icon-lab.webp",
    video: "icon-video.webp",
    official: "icon-official.webp",
    exam: "icon-exam.webp",
    missing: "icon-missing.webp"
  };
  const pilotFallbackIcons = {
    lesson: ICONS.lesson,
    summary: ICONS.pdf,
    presentation: ICONS.pdf,
    practice: ICONS.practice,
    solution: ICONS.solution,
    lab: ICONS.lab,
    video: ICONS.video,
    official: ICONS.doc,
    exam: ICONS.pdf,
    missing: ICONS.archive
  };
  const makePilotIcon = (kind) => {
    const image = el("img", {
      src: `../../assets/icons-3d/${pilotIconFiles[kind] || pilotIconFiles.official}`,
      alt: "",
      "aria-hidden": "true"
    });
    image.addEventListener("error", () => {
      image.replaceWith(el("span", {
        className: "pilot-icon-fallback",
        innerHTML: pilotFallbackIcons[kind] || ICONS.doc,
        "aria-hidden": "true"
      }));
    }, { once: true });
    return image;
  };

  const makeSearchableTile = (item, tabId, tabLabel, groupLabel, terms = [], searchItems = []) => {
    if (!isElectricityPilot) return makeTileBtn(item);
    if (isMissingMaterial(item)) return isPilotAdmin ? makeTileBtn(item) : null;

    const searchId = `course-search-target-${++pilotSearchSequence}`;
    pilotSearchEntries.push({
      id: searchId,
      label: item.label,
      kind: item.url ? item.kind || "lesson" : "missing",
      tabId,
      tabLabel,
      groupLabel,
      terms: [groupLabel, ...terms].filter(Boolean).join(" ")
    });
    searchItems.forEach((searchItem) => {
      pilotSearchEntries.push({
        id: searchId,
        label: searchItem.label,
        kind: item.kind || "video",
        tabId,
        tabLabel,
        groupLabel: searchItem.terms ? `${groupLabel} · ${searchItem.terms}` : groupLabel,
        terms: [groupLabel, ...terms, searchItem.terms].filter(Boolean).join(" ")
      });
    });
    return makeTileBtn({ ...item, searchTarget: searchId });
  };

  const makeTileBtn = (item) => {
    const isMissing = isElectricityPilot && isMissingMaterial(item);
    if (isMissing && !isPilotAdmin) return null;
    const kind = isMissing ? "missing" : item.kind || "lesson";
    const isPending = isMissing || !item.url;
    const cls = ["subpage-btn", kind !== "lesson" ? kind : "", item.full ? "full" : "", isPending ? "pending" : ""]
      .filter(Boolean)
      .join(" ");
    const icon = isElectricityPilot
      ? el("span", { className: "subpage-icon" }, [makePilotIcon(kind)])
      : el("span", { className: "subpage-icon", innerHTML: ICONS[kind] || ICONS.lesson });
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
    if (item.url && !isMissing) {
      const openNew = /^https?:\/\//i.test(item.url) || /\.(pdf|pptx?|docx?|xlsx?|rar|zip|ms14|ino|py|c|h|lib|md|json|txt|uvproj|uvopt|hex|lst|exe)(\?|#|$)/i.test(item.url);
      return el(
        "a",
        {
          className: cls,
          href: item.url,
          "data-search-target": item.searchTarget,
          target: openNew ? "_blank" : null,
          rel: openNew ? "noopener" : null
        },
        [icon, label]
      );
    }
    return el("span", {
      className: cls,
      title: "חומר חסר — יתווסף בהמשך",
      "data-search-target": item.searchTarget
    }, [icon, label]);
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
    if (isElectricityPilot) {
      const baseUrl = new URL(dataUrl, location.href);
      const videoRefs = [];
      const packNames = new Set();
      (course.chapters || []).forEach((chapter) => {
        (chapter.items || []).forEach((item) => {
          if (item.kind !== "video" || isMissingMaterial(item)) return;
          const videoUrl = new URL(item.url, baseUrl);
          const pack = videoUrl.searchParams.get("pack");
          const id = videoUrl.searchParams.get("id");
          if (!pack && !id) return;
          if (!pack || !id || !/^[a-z0-9_-]+$/i.test(pack) || !/^[a-z0-9_-]+$/i.test(id)) {
            throw new Error(`Invalid video pack reference: ${item.url}`);
          }
          videoRefs.push({ item, pack, id });
          packNames.add(pack);
        });
      });
      const packData = new Map(await Promise.all(
        [...packNames].map(async (pack) => {
          const response = await fetch(new URL(`solutions/${pack}.json`, baseUrl));
          if (!response.ok) throw new Error(`Video index ${pack}: HTTP ${response.status}`);
          return [pack, await response.json()];
        })
      ));
      videoRefs.forEach(({ item, pack, id }) => {
        const packItem = (packData.get(pack).items || []).find((entry) => entry.id === id);
        if (!packItem) throw new Error(`Video entry ${id} not found in ${pack}`);
        const searchItems = (packItem.sections || []).flatMap((section) =>
          (section.videos || [])
            .filter((video) => video.title)
            .map((video) => ({ label: video.title, terms: section.heading || "" }))
        );
        videoSearchItemsByUrl.set(item.url, searchItems);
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
    const visibleLabs = course.slug === "linear-circuits" && isElectricityPilot
      ? course.labs.filter((lab) => isPilotAdmin
          ? true
          : (lab.items || []).some((item) => !isMissingMaterial(item) && item.url))
      : course.labs;
    sections.push({
      id: "labs",
      label: course.labsTabLabel || "מעבדות",
      count: visibleLabs.length,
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
      render: () => renderExamsCatalog(course.exams, "exams", course.exams.tabLabel || "בחינות גמר")
    });
  }

  if (Array.isArray(course.extraExams)) {
    course.extraExams.forEach((ex, i) => {
      if (!ex || !ex.tabLabel) return;
      const items = Array.isArray(ex.items) ? ex.items : [];
      if (!items.length) return;
      sections.push({
        id: ex.id || `exams-extra-${i + 1}`,
        label: ex.tabLabel,
        count: items.length,
        render: () => renderExamsCatalog(ex, ex.id || `exams-extra-${i + 1}`, ex.tabLabel)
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
    placeholder: isElectricityPilot ? "חיפוש בכל הקורס…" : "חיפוש בתוך הלשונית הפעילה…",
    "aria-label": isElectricityPilot ? "חיפוש בכל הקורס" : "חיפוש בתוכן הקורס",
    autocomplete: "off",
    "aria-controls": isElectricityPilot ? "course-search-results" : null,
    "aria-expanded": isElectricityPilot ? "false" : null
  });
  const searchStatus = el("span", { className: "course-search-status", "aria-live": "polite" });
  const searchResults = isElectricityPilot
    ? el("div", {
        id: "course-search-results",
        className: "course-search-results",
        role: "listbox",
        hidden: true
      })
    : null;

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

  const normalizeSearchText = (value) => value
    .normalize("NFKC")
    .toLowerCase()
    .replace(/[ךםןףץ]/g, (letter) => ({ ך: "כ", ם: "מ", ן: "נ", ף: "פ", ץ: "צ" })[letter])
    .replace(/[׳״'‘’“”"]/g, "")
    .replace(/[\u0591-\u05C7]/g, "")
    .replace(/\s+/g, " ")
    .trim();

  let visibleSearchOptions = [];
  let activeSearchOption = -1;
  let searchHighlightTimer = 0;
  let highlightedSearchTarget = null;
  const hideSearchResults = () => {
    if (!searchResults) return;
    searchResults.hidden = true;
    searchInput.setAttribute("aria-expanded", "false");
    searchInput.removeAttribute("aria-activedescendant");
    visibleSearchOptions = [];
    activeSearchOption = -1;
  };

  const chooseSearchResult = (entry) => {
    activateTab(entry.tabId, { updateHash: true });
    hideSearchResults();
    searchInput.value = "";
    searchStatus.textContent = "";
    const target = root.querySelector(`[data-search-target="${entry.id}"]`);
    if (!target) return;
    for (let parent = target; parent && parent !== root; parent = parent.parentElement) {
      if (parent.tagName === "DETAILS") parent.open = true;
    }
    target.scrollIntoView({ behavior: "smooth", block: "center" });
    if (highlightedSearchTarget) highlightedSearchTarget.classList.remove("search-result-highlight");
    window.clearTimeout(searchHighlightTimer);
    highlightedSearchTarget = target;
    target.classList.add("search-result-highlight");
    searchHighlightTimer = window.setTimeout(() => {
      target.classList.remove("search-result-highlight");
      if (highlightedSearchTarget === target) highlightedSearchTarget = null;
    }, 2000);
  };

  const setActiveSearchOption = (index) => {
    activeSearchOption = (index + visibleSearchOptions.length) % visibleSearchOptions.length;
    visibleSearchOptions.forEach((option, optionIndex) => {
      const active = optionIndex === activeSearchOption;
      option.setAttribute("aria-selected", active ? "true" : "false");
      if (active) {
        searchInput.setAttribute("aria-activedescendant", option.id);
        option.scrollIntoView({ block: "nearest" });
      }
    });
  };

  const renderGlobalSearch = () => {
    const query = normalizeSearchText(searchInput.value);
    searchResults.replaceChildren();
    activeSearchOption = -1;
    visibleSearchOptions = [];
    if (!query) {
      hideSearchResults();
      searchStatus.textContent = "";
      return;
    }

    const matches = pilotSearchEntries.filter((entry) =>
      normalizeSearchText(`${entry.label} ${entry.tabLabel} ${entry.terms}`).includes(query)
    );
    if (!matches.length) {
      searchResults.append(el("div", { className: "course-search-empty", role: "status" }, "אין תוצאות"));
    } else {
      const groups = new Map();
      matches.forEach((entry) => {
        if (!groups.has(entry.tabLabel)) groups.set(entry.tabLabel, []);
        groups.get(entry.tabLabel).push(entry);
      });
      for (const [label, entries] of groups) {
        searchResults.append(el("div", { className: "course-search-group", role: "presentation" }, label));
        entries.forEach((entry) => {
          const option = el(
            "button",
            {
              type: "button",
              id: `course-search-option-${visibleSearchOptions.length}`,
              className: `course-search-option kind-${entry.kind}`,
              role: "option",
              "aria-selected": "false",
              onClick: () => chooseSearchResult(entry)
            },
            [
              makePilotIcon(entry.kind),
              el("span", { className: "course-search-option-copy" }, [
                el("span", { className: "course-search-option-title" }, entry.label),
                entry.groupLabel ? el("small", {}, entry.groupLabel) : null
              ])
            ]
          );
          visibleSearchOptions.push(option);
          searchResults.append(option);
        });
      }
    }
    searchResults.hidden = false;
    searchInput.setAttribute("aria-expanded", "true");
    searchStatus.textContent = matches.length ? `נמצאו ${matches.length} תוצאות` : "";
  };

  let clearSearchButton = null;
  if (isElectricityPilot) {
    clearSearchButton = el("button", {
      type: "button",
      className: "course-search-clear",
      "aria-label": "נקה חיפוש",
      title: "נקה חיפוש",
      onClick: () => {
        searchInput.value = "";
        renderGlobalSearch();
        searchInput.focus();
      }
    }, "×");
    searchInput.addEventListener("input", renderGlobalSearch);
    searchInput.addEventListener("keydown", (event) => {
      if (event.key === "ArrowDown" && visibleSearchOptions.length) {
        event.preventDefault();
        setActiveSearchOption(activeSearchOption + 1);
      } else if (event.key === "ArrowUp" && visibleSearchOptions.length) {
        event.preventDefault();
        setActiveSearchOption(activeSearchOption < 0 ? visibleSearchOptions.length - 1 : activeSearchOption - 1);
      } else if (event.key === "Enter" && activeSearchOption >= 0) {
        event.preventDefault();
        visibleSearchOptions[activeSearchOption].click();
      } else if (event.key === "Escape") {
        hideSearchResults();
      }
    });
    document.addEventListener("click", (event) => {
      if (!event.target.closest(".course-search-control")) hideSearchResults();
    });
  } else {
    searchInput.addEventListener("input", applySearch);
  }

  const searchControl = isElectricityPilot
    ? el("div", { className: "course-search-control" }, [searchInput, clearSearchButton, searchResults])
    : searchInput;

  const hasPending = (course.chapters || []).some((ch) =>
    (ch.items || []).some((item) =>
      isElectricityPilot ? isPilotAdmin && isMissingMaterial(item) : !item.url
    )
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
    el("div", { className: "course-search-row" }, [searchControl, searchStatus])
  ]);

  tablist.addEventListener("click", () => {
    if (!isElectricityPilot && searchInput.value.trim()) applySearch();
  });

  const courseTabs = isElectricityPilot
    ? el("div", { className: "course-tabs-sticky" }, tablist)
    : tablist;
  root.replaceChildren(courseBar, courseTabs, panelsWrap);

  const hashId = location.hash.replace(/^#/, "");
  if (hashId && sections.some((section) => section.id === hashId)) {
    activateTab(hashId);
  } else if (sections.length) {
    activateTab(sections[0].id);
  }
  window.addEventListener("hashchange", () => {
    const nextHashId = location.hash.replace(/^#/, "");
    if (sections.some((section) => section.id === nextHashId)) {
      activateTab(nextHashId);
    } else if (sections.length) {
      activateTab(sections[0].id);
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
        const chapterSearchTarget = isElectricityPilot
          ? `course-search-target-${++pilotSearchSequence}`
          : null;
        if (isElectricityPilot) {
          pilotSearchEntries.push({
            id: chapterSearchTarget,
            label: `${ch.number}. ${ch.title}`,
            kind: "lesson",
            tabId: "chapters",
            tabLabel: data.chaptersTabLabel || "פרקי לימוד",
            groupLabel: `${ch.number}. ${ch.title}`,
            terms: ch.title
          });
        }
        const subtopicSearchTargets = [];
        if (isElectricityPilot && Array.isArray(ch.subtopics)) {
          ch.subtopics.forEach((subtopic) => {
            const searchTarget = `course-search-target-${++pilotSearchSequence}`;
            subtopicSearchTargets.push(searchTarget);
            pilotSearchEntries.push({
              id: searchTarget,
              label: subtopic,
              kind: "lesson",
              tabId: "chapters",
              tabLabel: data.chaptersTabLabel || "פרקי לימוד",
              groupLabel: `${ch.number}. ${ch.title}`,
              terms: ch.title
            });
          });
        }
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
        const regularItems = allItems.filter((it) =>
          (it.kind || "lesson") !== "video" || (isElectricityPilot && isMissingMaterial(it))
        );
        const videoItems = allItems.filter((it) =>
          it.kind === "video" && (!isElectricityPilot || !isMissingMaterial(it))
        );
        const videoCount = videoItems.reduce((total, item) => {
          const labelCount = (item.label || "").match(/\((\d+)\)/);
          const count = Number.isInteger(item.videoCount)
            ? item.videoCount
            : labelCount
              ? Number(labelCount[1])
              : 0;
          return total + count;
        }, 0);
        const videoHeading = videoCount
          ? `סרטוני הסבר (${videoCount})`
          : videoItems.length === 1
            ? videoItems[0].label || "סרטוני הסבר"
            : "סרטוני הסבר";

        const subpages = el(
          "div",
          { className: "subpage-grid" },
          regularItems.map((item) =>
            makeSearchableTile(
              item,
              "chapters",
              data.chaptersTabLabel || "פרקי לימוד",
              `${ch.number}. ${ch.title}`,
              [ch.title]
            )
          )
        );

        const makeVideoThumbCard = (v) => {
          const rawLabel = v.label || "וידאו הסבר";
          const isPractice = /תרגול/.test(rawLabel);
          const badgeText = v.duration || (isPractice ? "וידאו תרגול" : "וידאו תיאוריה");
          const videoSearchTarget = isElectricityPilot
            ? `course-search-target-${++pilotSearchSequence}`
            : null;
          if (isElectricityPilot) {
            pilotSearchEntries.push({
              id: videoSearchTarget,
              label: rawLabel,
              kind: v.url ? "video" : "missing",
              tabId: "chapters",
              tabLabel: data.chaptersTabLabel || "פרקי לימוד",
              groupLabel: `${ch.number}. ${ch.title}`,
              terms: ch.title
            });
          }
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
            v.url ? "a" : "span",
            {
              className: `video-thumb-card${isPractice ? " is-practice" : ""}`,
              href: v.url || null,
              "data-search-target": videoSearchTarget,
              target: v.url ? "_blank" : null,
              rel: v.url ? "noopener" : null
            },
            [
              el("div", { className: "video-thumb-box" }, [
                el("div", { className: "video-thumb-art", innerHTML: circuitSvg }),
                el("span", { className: "video-thumb-play", "aria-hidden": "true" }, "▶"),
                el("span", { className: "video-thumb-badge" }, badgeText)
              ])
            ]
          );
        };

        const videoSection = videoItems.length
          ? el("div", { className: "video-thumb-section" }, [
              el("div", { className: "video-thumb-heading" }, videoHeading),
              el(
                "div",
                { className: "video-thumb-grid" },
                isElectricityPilot
                  ? videoItems.map((item) =>
                      makeSearchableTile(
                        { ...item, label: "לצפייה בסרטונים", full: true },
                        "chapters",
                        data.chaptersTabLabel || "פרקי לימוד",
                        `${ch.number}. ${ch.title}`,
                        [ch.title, item.label || ""],
                        videoSearchItemsByUrl.get(item.url) || []
                      )
                    )
                  : videoItems.map(makeVideoThumbCard)
              )
            ])
          : null;

        const syllabusFold =
          ch.subtopics && ch.subtopics.length
            ? el("details", { className: "syllabus-fold" }, [
                el("summary", {}, `סעיפי סילבוס (${ch.subtopics.length})`),
                el(
                  "ol",
                  { className: "syllabus-list" },
                  ch.subtopics.map((st, index) =>
                    el("li", { "data-search-target": subtopicSearchTargets[index] || null }, st)
                  )
                )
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

        return el("details", { className: cardCls, "data-search-target": chapterSearchTarget }, [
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
                ? makeSearchableTile(
                    { ...data.labsBooklet, kind: data.labsBooklet.kind || (isElectricityPilot ? "lab" : "pdf") },
                    "labs",
                    data.labsTabLabel || "מעבדות",
                    data.labsBooklet.label
                  )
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
      data.labs.filter((lab) =>
        data.slug !== "linear-circuits" || !isElectricityPilot
          ? true
          : isPilotAdmin
            ? true
            : (lab.items || []).some((item) => !isMissingMaterial(item) && item.url)
      ).map((lab) => {
        const labSearchTarget = isElectricityPilot
          ? `course-search-target-${++pilotSearchSequence}`
          : null;
        if (isElectricityPilot) {
          pilotSearchEntries.push({
            id: labSearchTarget,
            label: lab.title,
            kind: "lab",
            tabId: "labs",
            tabLabel: data.labsTabLabel || "מעבדות",
            groupLabel: lab.title,
            terms: lab.chapterRef || ""
          });
        }
        return el("article", { className: "topic-card", "data-search-target": labSearchTarget }, [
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
            el(
              "div",
              { className: "subpage-grid" },
              (lab.items || []).map((item) =>
                makeSearchableTile(
                  item,
                  "labs",
                  data.labsTabLabel || "מעבדות",
                  lab.title,
                  [lab.chapterRef || ""]
                )
              )
            ),
            lab.tasks && lab.tasks.length
              ? el("details", { className: "syllabus-fold" }, [
                  el("summary", {}, `מטרות הניסוי (${lab.tasks.length})`),
                  el("ul", { className: "syllabus-list" }, lab.tasks.map((t) => el("li", {}, t)))
                ])
              : null
          ])
        ]);
      })
    );

    return [intro, grid];
  }

  function renderDocsAndFormulas(data, goTab) {
    const docsTabLabel = data.docsTabLabel || "נוסחאון ומסמכים";
    const documents = [...(data.officialDocs || [])];
    if (data.formulas && data.formulas.pdfUrl) {
      documents.splice(Math.min(1, documents.length), 0, {
        label: data.formulas.pdfLabel || "פתיחת הנוסחאון (PDF)",
        url: data.formulas.pdfUrl,
        kind: data.formulas.kind || (isElectricityPilot ? "official" : "pdf")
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
                  makeSearchableTile(
                    { ...doc, kind: doc.kind || (doc.primary ? "official" : "lesson") },
                    "formulas",
                    docsTabLabel,
                    data.officialDocsTitle || "מסמכים ונוסחאון"
                  )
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
          f.pages.map((p) => {
            const searchTarget = isElectricityPilot
              ? `course-search-target-${++pilotSearchSequence}`
              : null;
            if (isElectricityPilot) {
              pilotSearchEntries.push({
                id: searchTarget,
                label: `עמוד ${p.page} — ${p.title || ""}`,
                kind: "official",
                tabId: "formulas",
                tabLabel: docsTabLabel,
                groupLabel: `מיפוי נוסחאון · עמוד ${p.page}`,
                terms: [p.title, p.summary, p.chapterRef].filter(Boolean).join(" ")
              });
            }
            return el("article", { className: "formula-card", "data-search-target": searchTarget }, [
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
            ]);
          })
        )
      ])
    ]) : null;

    return [docsCard, formulasCard];
  }

  function renderExamsCatalog(exams, tabId, tabLabel) {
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
              exams.items.map((item) => {
                const examTarget = isElectricityPilot
                  ? `course-search-target-${++pilotSearchSequence}`
                  : null;
                if (isElectricityPilot) {
                  pilotSearchEntries.push({
                    id: examTarget,
                    label: `${item.year} — ${item.code || exams.code || ""}`,
                    kind: item.kind || (isElectricityPilot ? "exam" : "pdf"),
                    tabId,
                    tabLabel,
                    groupLabel: `${item.year} — ${item.code || exams.code || ""}`,
                    terms: `${item.year} ${item.code || exams.code || ""} ${item.session || ""}`
                  });
                }
                return el("article", { className: "exam-card", "data-search-target": examTarget }, [
                  el("div", { className: "exam-card-top" }, [
                    el("span", { className: "exam-year" }, String(item.year)),
                    item.session ? el("span", { className: "exam-session" }, item.session) : null
                  ]),
                  el("div", { className: "exam-actions" }, [
                    makeSearchableTile({
                      label: `שאלון ${item.code || exams.code || ""} (PDF)`,
                      url: item.pdfUrl || item.examUrl,
                      kind: item.kind || "exam",
                      full: true
                    }, tabId, tabLabel, `${item.year} — ${item.code || exams.code || ""}`, [item.year, item.code || exams.code || "", item.session || ""]),
                    makeSearchableTile({
                      label: exams.solutionLabel || (item.solutionUrl ? "פתרון והדרכה" : "פתרון (יתווסף)"),
                      url: item.solutionUrl || null,
                      kind: item.solutionKind || (isElectricityPilot ? "solution" : "practice"),
                      full: true
                    }, tabId, tabLabel, `${item.year} — ${item.code || exams.code || ""}`, [item.year, item.code || exams.code || "", item.session || ""])
                  ])
                ]);
              })
            )
          : (exams.emptyNotice ? el("p", { className: "section-lead" }, exams.emptyNotice) : null)
      ])
    ]);

    return [card];
  }
})();
