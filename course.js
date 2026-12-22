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
    lab: '<svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 3h6M10 3v6l-5 9a2 2 0 0 0 1.7 3h10.6a2 2 0 0 0 1.7-3l-5-9V3"/></svg>'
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
      const openNew = /^https?:\/\//i.test(item.url) || /\.(pdf|mp4|pptx?|docx?)(\?|$)/i.test(item.url);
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
      fetch(lessonsUrl).catch(() => null)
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
      label: "פרקי לימוד",
      count: course.chapters.length,
      render: (goTab) => renderChaptersCatalog(course, goTab)
    });
  }

  if (Array.isArray(course.labs) && course.labs.length) {
    sections.push({
      id: "labs",
      label: "מעבדות",
      count: course.labs.length,
      render: (goTab) => renderLabsCatalog(course, goTab)
    });
  }

  if (course.formulas && Array.isArray(course.formulas.pages) && course.formulas.pages.length) {
    sections.push({
      id: "formulas",
      label: "נוסחאון ומסמכים",
      count: course.formulas.pages.length,
      render: (goTab) => renderDocsAndFormulas(course, goTab)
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
          el("span", { className: "legend-pending" }, "חסר / להשלמה")
        ]
      )
    ]),
    el("div", { className: "course-bar-head" }, [
      el("h2", {}, course.title),
      course.subtitle ? el("p", { className: "course-subtitle" }, course.subtitle) : null
    ]),
    tablist
  ]);

  root.replaceChildren(courseBar, panelsWrap);

  const hashId = location.hash.replace(/^#/, "");
  if (hashId && sections.some((s) => s.id === hashId)) {
    activateTab(hashId);
  }

  /* ---- Catalog Renderers ---- */
  function renderChaptersCatalog(data, goTab) {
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
          crossChips.push(
            el(
              "button",
              { type: "button", className: "cross-chip", onClick: () => goTab("labs", { updateHash: true }) },
              `מעבדה: ${ch.relatedLabs}`
            )
          );
        }

        const subpages = el(
          "div",
          { className: "subpage-grid" },
          (ch.items || []).map(makeTileBtn)
        );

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
          ch.fullWidth ? "full-span" : "",
          ch.track ? "track-electrical" : ""
        ].filter(Boolean).join(" ");

        return el("article", { className: cardCls }, [
          el("div", { className: "topic-card-head" }, [
            el("h3", {}, `${ch.number}. ${ch.title}`),
            badges.length ? el("div", { className: "topic-badges" }, badges) : null
          ]),
          el("div", { className: "topic-card-body" }, [
            subpages,
            crossChips.length ? el("div", { className: "card-cross-row" }, crossChips) : null,
            syllabusFold
          ])
        ]);
      })
    );

    return [grid];
  }

  function renderLabsCatalog(data, goTab) {
    const intro =
      data.labsLead || data.labsBooklet
        ? el("section", { className: "section-card" }, [
            el("div", { className: "section-card-head" }, [
              el("h3", {}, "מעבדה במבוא להנדסת חשמל (11.9011)"),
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
    const docsCard =
      Array.isArray(data.officialDocs) && data.officialDocs.length
        ? el("section", { className: "section-card" }, [
            el("div", { className: "section-card-head" }, [el("h3", {}, "מסמכי משרד החינוך הרשמיים")]),
            el("div", { className: "section-card-body" }, [
              el(
                "div",
                { className: "docs-row" },
                data.officialDocs.map((doc) =>
                  makeTileBtn({ label: doc.label, url: doc.url, kind: doc.primary ? "pdf" : "lesson" })
                )
              )
            ])
          ])
        : null;

    const f = data.formulas;
    const formulasCard = el("section", { className: "section-card" }, [
      el("div", { className: "section-card-head" }, [
        el("h3", {}, "מיפוי נוסחאון 711001 לפי עמודים"),
        f.pdfUrl
          ? makeTileBtn({ label: f.pdfLabel || "פתיחת הנוסחאון (PDF)", url: f.pdfUrl, kind: "pdf" })
          : null
      ]),
      el("div", { className: "section-card-body" }, [
        f.lead ? el("p", { className: "section-lead" }, f.lead) : null,
        el(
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
    ]);

    return [docsCard, formulasCard];
  }

  function renderExamsCatalog(exams) {
    const headActions = [
      exams.collectionUrl
        ? makeTileBtn({ label: exams.collectionLabel || "אוסף שאלות (PDF)", url: exams.collectionUrl, kind: "lesson" })
        : null,
      exams.portalUrl
        ? makeTileBtn({ label: exams.portalLabel || "מאגר משרד החינוך (bagmgr)", url: exams.portalUrl, kind: "pdf" })
        : null
    ].filter(Boolean);

    const card = el("section", { className: "section-card" }, [
      el("div", { className: "section-card-head" }, [
        el("h3", {}, exams.heading || "מאגר בחינות גמר לפי שנים"),
        headActions.length ? el("div", { className: "section-head-actions" }, headActions) : null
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
                    el("span", { className: "exam-session" }, item.session)
                  ]),
                  el("div", { className: "exam-actions" }, [
                    makeTileBtn({ label: `שאלון ${item.code || exams.code || ""} (PDF)`, url: item.pdfUrl, kind: "pdf", full: true }),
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
