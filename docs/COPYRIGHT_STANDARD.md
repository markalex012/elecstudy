# ElecStudy Copyright and Author Attribution Standard — CS-001 (v1.0)

- **Project ID:** 005
- **Approved Standard:** CS-001 — Copyright and Author Attribution Standard 1.0
- **Product Owner:** Mark Taslitski
- **Last Updated:** 2026-12-24T14:15:00+02:00

## 1. Mandatory Exact Attribution String

```text
Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239
```

- **Direction:** `LTR` (`dir="ltr"`)
- **Email link:** `mailto:markalex012@gmail.com`
- **WhatsApp link:** `https://wa.me/972507612239`
- **Displayed WhatsApp number:** `050-7612239`
- **Immutability:** Never translate, reorder name, or auto-increment the copyright year without explicit Product Owner approval.

## 2. Centralized Configuration (Target for Phase 1)

Create a single shared configuration module `shared/site-config.js` (or `shared/copyright.js`) exporting:
- `year`: `"2026"`
- `siteName`: `"ElecStudy.org"`
- `brand`: `"Electronics Education"`
- `author`: `"Taslitski Mark"`
- `email`: `"markalex012@gmail.com"`
- `whatsappDisplay`: `"050-7612239"`
- `whatsappUrl`: `"https://wa.me/972507612239"`
- `fullText`: `"Copyright © 2026 ElecStudy.org – Electronics Education Taslitski Mark markalex012@gmail.com WhatsApp 050-7612239"`

And a reusable footer injector `shared/footer.js` + print-safe CSS rules in `style.css` so every HTML page and printable view renders the exact CS-001 footer automatically.

## 3. Document Coverage Rules

| Document Ownership | Required Action |
|---|---|
| **ElecStudy-owned HTML pages** | Reusable global footer (`dir="ltr"`, keyboard-accessible links, visible on mobile & `@media print`). |
| **ElecStudy-owned PDFs** (labs, practice sets, summaries, presentations) | Subtle `LTR` copyright footer on every page/slide; never obscure diagrams, equations, or page numbers. |
| **ElecStudy-owned DOCX / PPTX / XLSX** | Copyright footer on every page/slide/print sheet. |
| **Third-party materials** (Ministry of Education `711001`/`815381`, MAHAT `90711`, publisher/teacher materials) | **Preserve original copyright untouched.** Never claim ElecStudy ownership; display CS-001 only on the surrounding ElecStudy portal page. |
