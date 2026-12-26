/* ElecStudy.org — Centralized Site & Copyright Configuration (DF-001 / CS-001) */
(function (global) {
  "use strict";

  const COPYRIGHT = Object.freeze({
    year: "2026",
    siteName: "ElecStudy.org",
    brand: "Electronics Education",
    author: "Taslitski Mark",
    email: "markalex012@gmail.com",
    emailHref: "mailto:markalex012@gmail.com",
    whatsappDisplay: "050-7612239",
    whatsappHref: "https://wa.me/972507612239",
    fullText:
      "Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239"
  });

  const SIDEBAR = Object.freeze({
    brandTitle: "ElecStudy",
    brandIcon: "Icon.jpg",
    featured: null,
    groups: [
      {
        title: "ElectronLab",
        icon: "◈",
        bidi: true,
        links: [
          { label: "דף הבית — אלקטרוניקה ומחשבים", href: "./" },
          { label: "תורת חשמל", href: "courses/electricity/#chapters" },
          { label: "אלקטרוניקה תקבילית", href: "courses/analog/#chapters" },
          { label: "אלקטרוניקה ספרתית", href: "courses/digital/#chapters" },
          { label: "מעגלים ליניאריים", href: "courses/linear-circuits/#chapters" },
          { label: "ציוד, ערכות ופרויקטים", href: "projects/equipment/" }
        ]
      },
      {
        title: "ElectricLab",
        icon: "ϟ",
        bidi: true,
        links: [
          { label: "ElectricLab 2036 — 30 פרויקטים להנדסת חשמל", href: "https://markalex012.github.io/electrolab-he/electriclab2036/index.html" },
          { label: "הנדסת חשמל (בקרוב)", href: "#electrical-track" }
        ]
      },
      {
        title: "MechaLab",
        icon: "⚙",
        bidi: true,
        links: [
          { label: "הנדסת מכטרוניקה (בקרוב)", href: "#mechatronics-track" }
        ]
      },
      {
        title: "קורסים AI",
        icon: "AI",
        links: [
          { label: "הנדסת פרומטים להנדסת חשמל", href: "https://markalex012.github.io/academic-writing-lab/prompt-engineering-electrical/" },
          { label: "הנדסת פרומטים לניהול ושיווק", href: "https://markalex012.github.io/academic-writing-lab/prompt-engineering-business/" },
          { label: "מעבדת הפער המחקרי", href: "https://markalex012.github.io/research-gap-lab/" },
          { label: "מעבדת קריאה ביקורתית", href: "https://markalex012.github.io/academic-reading-lab/" },
          { label: "מעבדת חקירת תוצאות מחקר", href: "https://markalex012.github.io/data-analysis-lab/" },
          { label: "לומדים לכתוב טענה שאפשר לבדוק", href: "https://markalex012.github.io/academic-writing-lab/" }
        ]
      },
      {
        title: "פרויקטים אישיים",
        icon: "▥",
        links: [
          { label: "סטודיו ביתי להתעמלות", href: "https://markalex012.github.io/forma-home-studio/" },
          { label: "קריוקה", href: "https://markalex012.github.io/karaoke/" }
        ]
      }
    ],
    youtube: {
      title: "MyYouTube",
      links: [
        { label: "לערוץ YouTube", href: "https://www.youtube.com/@markalex012", bidi: false },
        { label: "C Language Course", href: "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ferR-mnLwaVYHDRpZrD3C", bidi: true },
        { label: "הרצאות Silicon Labs", href: "https://www.youtube.com/playlist?list=PLfOLrvQnsct1ggig2II5_RCJMCl_34Jy0", bidi: true },
        { label: "פרויקטים של מרק טסליצקי", href: "https://www.youtube.com/playlist?list=PLfOLrvQnsct1Th6fPx2s_sbluvTxhecI9", bidi: true },
        { label: "ComputerNetworks", href: "https://www.youtube.com/playlist?list=PLfOLrvQnsct0dEGU56QtcDeNhKl-VH5Hd", bidi: true },
        { label: "AI ORT Science", href: "https://www.youtube.com/playlist?list=PLQ1oeADlBeFQ", bidi: true },
        { label: "AI ORT Vibe Coding", href: "https://www.youtube.com/playlist?list=PLZZS51y0NFIE", bidi: true },
        { label: "AI ORT Prompt Engineering", href: "https://www.youtube.com/playlist?list=PLMa2NUdlhnJo", bidi: true },
        { label: "AI ORT Presentations", href: "https://www.youtube.com/playlist?list=PLPJnhz5n9Mw0", bidi: true }
      ]
    }
  });

  global.ELECSTUDY_CONFIG = Object.freeze({
    projectId: "005",
    copyright: COPYRIGHT,
    sidebar: SIDEBAR
  });
})(window);
