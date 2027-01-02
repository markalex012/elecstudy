/* ElecStudy — Reusable HTML Lesson & Lab Renderer */

(async function initLessonPage() {
  const root = document.getElementById("lesson-root");
  if (!root) return;

  const params = new URLSearchParams(location.search);
  const requestedId = params.get("id") || "ch1";
  const packParam = params.get("pack") || "";
  const validPackParam = /^[a-z0-9_-]+$/i.test(packParam) ? packParam : "";
  const dataUrl = validPackParam
    ? `solutions/${validPackParam}.json?v=6`
    : (root.dataset.lessons || "lessons.json");

  const formatRichText = (text) => {
    const frag = document.createDocumentFragment();
    const re = /([A-Za-zεΔδ])_([A-Za-z0-9א-ת]+)(\*)?/g;
    let last = 0;
    let m;
    while ((m = re.exec(text)) !== null) {
      if (m.index > last) frag.append(document.createTextNode(text.slice(last, m.index)));
      const span = document.createElement("span");
      span.className = "math-inline";
      span.append(document.createTextNode(m[1]));
      const sub = document.createElement("sub");
      sub.textContent = m[2];
      span.append(sub);
      if (m[3]) {
        const sup = document.createElement("sup");
        sup.textContent = m[3];
        span.append(sup);
      }
      frag.append(span);
      last = re.lastIndex;
    }
    if (last < text.length) frag.append(document.createTextNode(text.slice(last)));
    return frag;
  };

  const el = (tag, props = {}, children = []) => {
    const node = document.createElement(tag);
    for (const [k, v] of Object.entries(props)) {
      if (v === null || v === undefined || v === false) continue;
      if (k === "className") node.className = v;
      else if (k === "innerHTML") node.innerHTML = v;
      else node.setAttribute(k, v === true ? "" : String(v));
    }
    for (const child of [].concat(children)) {
      if (child === null || child === undefined || child === false) continue;
      node.append(typeof child === "string" ? formatRichText(child) : child);
    }
    return node;
  };

  let pack;
  try {
    const res = await fetch(dataUrl);
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    pack = await res.json();
  } catch (err) {
    root.replaceChildren(
      el("div", { className: "course-error", role: "alert" }, `לא ניתן לטעון את תוכן השיעור (${err.message}).`)
    );
    return;
  }

  const items = pack.items || [];
  const idx = items.findIndex((x) => x.id === requestedId);
  const lesson = idx >= 0 ? items[idx] : items[0];
  if (!lesson) {
    root.replaceChildren(el("div", { className: "course-error" }, "השיעור המבוקש לא נמצא."));
    return;
  }

  document.title = `${lesson.title} | ${pack.courseTitle} | ElecStudy`;

  const backHref = lesson.backHash ? `./${lesson.backHash}` : "./";

  const header = el("header", { className: "lesson-header" }, [
    el("div", { className: "lesson-header-top" }, [
      el("nav", { className: "breadcrumbs", "aria-label": "מיקום באתר" }, [
        el("a", { href: "../../" }, "ראשי"),
        el("span", { className: "sep", "aria-hidden": "true" }, "/"),
        el("a", { href: backHref }, pack.courseTitle),
        el("span", { className: "sep", "aria-hidden": "true" }, "/"),
        el("span", { "aria-current": "page" }, lesson.shortTitle || lesson.title)
      ]),
      el("div", { className: "course-meta" }, [
        ...(lesson.badges || []).map((b) =>
          el("span", { className: `meta-pill${b.accent ? " accent" : ""}` }, b.label)
        )
      ])
    ]),
    el("h2", {}, lesson.title),
    lesson.lead ? el("p", { className: "lesson-lead" }, lesson.lead) : null,
    Array.isArray(lesson.channels) && lesson.channels.length
      ? el("div", { className: "course-meta lesson-video-channels", "aria-label": "ערוצי YouTube" }, [
          el("strong", {}, "ערוצים:"),
          ...lesson.channels.map((channel) =>
            el("span", { className: "meta-pill", dir: "auto" }, channel)
          )
        ])
      : null,
    el("div", { className: "lesson-actions" }, [
      el("a", { className: "subpage-btn practice", href: backHref }, "→ חזרה לקטלוג הקורס"),
      ...(lesson.links || []).map((lnk) =>
        el(
          "a",
          {
            className: `subpage-btn${lnk.kind ? " " + lnk.kind : ""}`,
            href: lnk.url,
            target: "_blank",
            rel: "noopener"
          },
          lnk.label
        )
      )
    ])
  ]);

  const bodyNodes = [];

  function renderBlocks(blocks, target) {
    (blocks || []).forEach((blk) => {
      if (blk.subheading) target.push(el("h4", { className: "step-subheading" }, blk.subheading));
      if (blk.text) target.push(el("p", { className: blk.bold ? "exam-statement-p" : "" }, blk.text));
      if (blk.mathml) target.push(el("div", { className: "eq-center", innerHTML: blk.mathml }));
      if (blk.img) {
        target.push(
          el("figure", { className: "diagram-figure" }, [
            el("img", { className: "exam-orig-img", src: blk.img, alt: blk.caption || "", loading: "lazy" }),
            blk.caption ? el("figcaption", {}, blk.caption) : null
          ])
        );
      }
      if (blk.svg) {
        target.push(
          el("figure", { className: "diagram-figure" }, [
            el("div", { innerHTML: blk.svg }),
            blk.caption ? el("figcaption", {}, blk.caption) : null
          ])
        );
      }
      if (blk.verify) {
        target.push(
          el("div", { className: "callout-verify" }, [
            el("strong", {}, blk.verify.title || "בדיקת התוצאה"),
            blk.verify.text ? el("p", {}, blk.verify.text) : null,
            blk.verify.mathml ? el("div", { className: "eq-center", innerHTML: blk.verify.mathml }) : null
          ])
        );
      }
      if (blk.table && Array.isArray(blk.table.headers)) {
        target.push(
          el("div", { className: "lab-table-wrap" }, [
            el("table", { className: "lab-table" }, [
              el("thead", {}, [
                el("tr", {}, blk.table.headers.map((h) => el("th", { scope: "col" }, h)))
              ]),
              el(
                "tbody",
                {},
                (blk.table.rows || []).map((row) =>
                  el(
                    "tr",
                    {},
                    row.map((cell) =>
                      cell && typeof cell === "object" && cell.html
                        ? el("td", { innerHTML: cell.html })
                        : el("td", {}, cell)
                    )
                  )
                )
              )
            ])
          ])
        );
      }
      if (blk.tips) {
        target.push(
          el("div", { className: "callout-tips" }, [
            el("strong", {}, blk.tips.title || "דגשים חשובים לתלמידים"),
            el("ul", { className: "lesson-list" }, (blk.tips.items || []).map((t) => el("li", {}, t)))
          ])
        );
      }
      if (Array.isArray(blk.steps) && blk.steps.length) {
        target.push(
          el("ol", { className: "solution-steps" }, blk.steps.map((st) => el("li", {}, st)))
        );
      }
      if (Array.isArray(blk.links) && blk.links.length) {
        target.push(
          el(
            "div",
            { className: "subpage-links", style: "margin-top:8px;" },
            blk.links.map((lnk) =>
              el(
                "a",
                {
                  className: `subpage-btn${lnk.kind ? " " + lnk.kind : ""}`,
                  href: lnk.url,
                  target: lnk.url && lnk.url.startsWith("http") ? "_blank" : "_self",
                  rel: lnk.url && lnk.url.startsWith("http") ? "noopener" : undefined
                },
                lnk.label
              )
            )
          )
        );
      }
    });
  }

  /* Render theory / lab sections */
  (lesson.sections || []).forEach((sec) => {
    const children = [el("h3", {}, sec.heading)];

    (sec.paragraphs || []).forEach((p) => children.push(el("p", {}, p)));

    if (Array.isArray(sec.blocks)) {
      renderBlocks(sec.blocks, children);
    }

    if (Array.isArray(sec.videos) && sec.videos.length) {
      children.push(
        el(
          "div",
          { className: "video-grid" },
          sec.videos.map((v) => {
            const vidMatch = (v.url || "").match(/(?:v=|youtu\.be\/)([A-Za-z0-9_-]{11})/);
            const vidId = v.videoId || (vidMatch ? vidMatch[1] : "");
            const thumbUrl = vidId ? `https://i.ytimg.com/vi/${vidId}/hqdefault.jpg` : "";
            const thumb = thumbUrl
              ? el("img", { src: thumbUrl, alt: v.title || "", loading: "lazy" })
              : null;
            if (thumb) {
              thumb.addEventListener("error", () => {
                if (thumb.dataset.fallbackAttempted) {
                  thumb.remove();
                  return;
                }
                thumb.dataset.fallbackAttempted = "true";
                thumb.src = `https://i.ytimg.com/vi/${vidId}/mqdefault.jpg`;
              });
            }
            return el(
              "a",
              { className: "video-card", href: v.url, target: "_blank", rel: "noopener" },
              [
                el("div", { className: "video-thumb" }, [
                  thumb,
                  el("span", { className: "video-play-badge", "aria-hidden": "true" }, "▶")
                ]),
                el("div", { className: "video-card-body" }, [
                  el("h4", { className: "video-card-title" }, v.title || "סרטון הסבר"),
                  v.note ? el("p", {}, v.note) : null,
                  el("div", { className: "video-card-meta" }, [
                    el("span", { dir: "auto" }, v.channel || "YouTube"),
                    v.duration
                      ? el("span", { className: "video-card-duration", dir: "ltr", "aria-label": `משך ${v.duration}` }, v.duration)
                      : null,
                    el("span", { className: "video-yt-cta" }, [
                      el("span", { "aria-hidden": "true" }, "▶"),
                      "צפייה ב-YouTube"
                    ])
                  ])
                ])
              ]
            );
          })
        )
      );
    }

    if (Array.isArray(sec.bullets) && sec.bullets.length) {
      children.push(
        el(
          "ul",
          { className: "lesson-list" },
          sec.bullets.map((b) => el("li", {}, b))
        )
      );
    }

    if (Array.isArray(sec.formulas) && sec.formulas.length) {
      children.push(
        el(
          "div",
          { className: "formula-strip" },
          sec.formulas.map((f) =>
            el("div", { className: "formula-box" }, [
              el("span", { className: "formula-label" }, f.label),
              f.mathml
                ? el("div", { className: "formula-eq", innerHTML: f.mathml })
                : el("div", { className: "formula-eq" }, f.eq),
              f.note ? el("span", { className: "formula-note" }, f.note) : null
            ])
          )
        )
      );
    }

    if (sec.svg) {
      children.push(
        el("figure", { className: "diagram-figure" }, [
          el("div", { innerHTML: sec.svg }),
          sec.caption ? el("figcaption", {}, sec.caption) : null
        ])
      );
    }

    if (sec.table && Array.isArray(sec.table.headers)) {
      children.push(
        el("div", { className: "lab-table-wrap" }, [
          el("table", { className: "lab-table" }, [
            el("thead", {}, [
              el("tr", {}, sec.table.headers.map((h) => el("th", { scope: "col" }, h)))
            ]),
            el(
              "tbody",
              {},
              (sec.table.rows || []).map((row) =>
                el(
                  "tr",
                  {},
                  row.map((cell) =>
                    cell && typeof cell === "object" && cell.html
                      ? el("td", { innerHTML: cell.html })
                      : el("td", {}, cell)
                  )
                )
              )
            )
          ])
        ])
      );
    }

    bodyNodes.push(el("section", { className: "lesson-card" }, children));
  });

  /* Render Mike Electro Style multi-question accordion */
  if (Array.isArray(lesson.questions) && lesson.questions.length) {
    const qDetails = [];
    const navBar = el("nav", { className: "mike-q-nav", "aria-label": "ניווט בין שאלות" }, [
      el("span", { className: "mike-q-nav-title" }, `ניווט מהיר (${lesson.questions.length} שאלות):`)
    ]);
    lesson.questions.forEach((q, idx) => {
      const qId = q.id || `q-${idx + 1}`;
      const pill = el("a", { className: "mike-q-pill", href: `#${qId}` }, q.shortLabel || `שאלה ${idx + 1}`);
      pill.addEventListener("click", (ev) => {
        ev.preventDefault();
        const targetDet = qDetails[idx];
        if (targetDet) {
          targetDet.open = true;
          targetDet.scrollIntoView({ behavior: "smooth", block: "start" });
        }
      });
      navBar.appendChild(pill);
    });
    const toggleBtn = el("button", { type: "button", className: "mike-q-toggle-all" }, "פתח את כל הפתרונות");
    let allOpen = false;
    toggleBtn.addEventListener("click", () => {
      allOpen = !allOpen;
      qDetails.forEach((d) => { d.open = allOpen; });
      toggleBtn.textContent = allOpen ? "כווץ הכל" : "פתח את כל הפתרונות";
    });
    navBar.appendChild(toggleBtn);
    bodyNodes.push(navBar);

    lesson.questions.forEach((q, idx) => {
      const qId = q.id || `q-${idx + 1}`;
      const qBodyChildren = [];
      if (q.statement) {
        qBodyChildren.push(el("p", { className: "lesson-lead" }, formatRichText(q.statement)));
      }
      renderBlocks(q.blocks, qBodyChildren);
      const badgeTxt = q.badge || q.difficulty || "";
      const diffCls = badgeTxt === "קל" ? "diff-badge easy"
        : badgeTxt === "בינוני" ? "diff-badge medium"
        : badgeTxt === "מתקדם" ? "diff-badge hard"
        : "topic-badge";
      const sum = el("summary", {}, [
        el("span", { className: "mike-q-title" }, q.title || `שאלה ${idx + 1}`),
        el("span", { className: "mike-q-meta" }, [
          badgeTxt ? el("span", { className: diffCls }, badgeTxt) : null,
          el("span", { className: "mike-q-arrow", "aria-hidden": "true" }, "⌄")
        ])
      ]);
      const det = el("details", { className: "mike-q-card", id: qId }, [
        sum,
        el("div", { className: "mike-q-body" }, qBodyChildren)
      ]);
      if (q.open || idx === 0) det.open = true;
      qDetails.push(det);
      bodyNodes.push(det);
    });
  }

  /* Render worked examples */
  if (Array.isArray(lesson.examples) && lesson.examples.length) {
    const exCard = el("section", { className: "lesson-card" }, [
      el("h3", {}, lesson.examplesHeading || "דוגמאות פתורות בסגנון שאלון 711001"),
      ...lesson.examples.map((ex, i) =>
        el("article", { className: "example-box" }, [
          el("div", { className: "example-head" }, [
            el("strong", {}, ex.title || `דוגמה ${i + 1}`),
            ex.tag ? el("span", { className: "topic-badge" }, ex.tag) : null
          ]),
          el("div", { className: "example-body" }, [
            el("p", {}, ex.problem),
            el("details", { className: "solution-details" }, [
              el("summary", {}, "הצג פתרון שלב אחר שלב"),
              el(
                "ol",
                { className: "solution-steps" },
                (ex.steps || []).map((st) => el("li", {}, st))
              )
            ])
          ])
        ])
      )
    ]);
    bodyNodes.push(exCard);
  }

  /* Prev / Next navigation within same group (ch / lab / practice) */
  const sameGroup = validPackParam ? items : items.filter((x) => x.group === lesson.group);
  const gIdx = sameGroup.findIndex((x) => x.id === lesson.id);
  const prev = gIdx > 0 ? sameGroup[gIdx - 1] : null;
  const next = gIdx >= 0 && gIdx < sameGroup.length - 1 ? sameGroup[gIdx + 1] : null;
  const lessonHref = (id) => validPackParam
    ? `lesson.html?pack=${encodeURIComponent(validPackParam)}&id=${encodeURIComponent(id)}`
    : `lesson.html?id=${encodeURIComponent(id)}`;

  const pager = el("nav", { className: "lesson-pager", "aria-label": "ניווט בין שיעורים" }, [
    prev
      ? el("a", { className: "subpage-btn", href: lessonHref(prev.id) }, `→ הקודם: ${prev.shortTitle || prev.title || prev.id}`)
      : el("span", {}),
    el("a", { className: "subpage-btn practice", href: backHref }, "לכל פרקי הקורס"),
    next
      ? el("a", { className: "subpage-btn", href: lessonHref(next.id) }, `הבא: ${next.shortTitle || next.title || next.id} ←`)
      : el("span", {})
  ]);

  root.replaceChildren(header, ...bodyNodes, pager);

  /* Auto-open & scroll to anchored question (e.g. #exam-711003-2008-q5) */
  const hashId = decodeURIComponent((window.location.hash || "").replace(/^#/, ""));
  if (hashId) {
    const targetEl = document.getElementById(hashId);
    if (targetEl) {
      if (targetEl.tagName === "DETAILS") {
        root.querySelectorAll("details.mike-q-card").forEach((d) => { d.open = (d === targetEl); });
      }
      requestAnimationFrame(() => targetEl.scrollIntoView({ behavior: "instant", block: "start" }));
    }
  }
})();
