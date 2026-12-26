/**
 * ElecStudy.org — Cloudflare Worker + KV Visitor Counter
 * Tracks total visits + today's visits (Asia/Jerusalem timezone).
 *
 * KV binding required: VISITS_KV
 * Endpoints:
 *   GET /hit   -> increments total & today counters, returns { total, today, date }
 *   GET /stats -> returns current { total, today, date } without incrementing
 */

const ALLOWED_ORIGINS = [
  "https://markalex012.github.io",
  "https://elecstudy.org",
  "https://www.elecstudy.org",
  "http://localhost",
  "http://127.0.0.1",
];

function getIsraelDateKey() {
  return new Intl.DateTimeFormat("en-CA", {
    timeZone: "Asia/Jerusalem",
    year: "numeric",
    month: "2-digit",
    day: "2-digit",
  }).format(new Date()); // YYYY-MM-DD
}

function corsHeaders(request) {
  const origin = request.headers.get("Origin") || "";
  const allowed = ALLOWED_ORIGINS.some((o) => origin.startsWith(o)) ? origin : "*";
  return {
    "Access-Control-Allow-Origin": allowed,
    "Access-Control-Allow-Methods": "GET, OPTIONS",
    "Access-Control-Allow-Headers": "Content-Type",
    "Cache-Control": "no-store, max-age=0",
    "Content-Type": "application/json; charset=utf-8",
  };
}

export default {
  async fetch(request, env) {
    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: corsHeaders(request) });
    }

    const url = new URL(request.url);
    const path = url.pathname.replace(/\/+$/, "") || "/stats";
    const dateKey = getIsraelDateKey();
    const todayKvKey = `day:${dateKey}`;

    const [rawTotal, rawToday] = await Promise.all([
      env.VISITS_KV.get("total"),
      env.VISITS_KV.get(todayKvKey),
    ]);

    let total = parseInt(rawTotal || "0", 10) || 0;
    let today = parseInt(rawToday || "0", 10) || 0;

    if (path === "/hit") {
      total += 1;
      today += 1;
      await Promise.all([
        env.VISITS_KV.put("total", String(total)),
        env.VISITS_KV.put(todayKvKey, String(today), { expirationTtl: 60 * 60 * 24 * 60 }),
      ]);
    }

    return new Response(JSON.stringify({ total, today, date: dateKey }), {
      status: 200,
      headers: corsHeaders(request),
    });
  },
};
