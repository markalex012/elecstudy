# ElecStudy Cloudflare Worker + KV Visitor Counter

## Quick Setup (60 seconds in Cloudflare Dashboard — no CLI required)
1. Open https://dash.cloudflare.com/ → **Storage & Databases → Workers KV** → **Create a namespace** named `VISITS_KV`.
2. Go to **Workers & Pages → Create → Create Worker**, name it `elecstudy-counter`, click **Deploy**, then **Edit code**, paste `worker.js`, and click **Deploy**.
3. Open **Settings → Bindings → Add → KV namespace**:
   - Variable name: `VISITS_KV`
   - KV namespace: `VISITS_KV`
   - Save.
4. Copy your Worker URL (e.g. `https://elecstudy-counter.<your-subdomain>.workers.dev`) and put it in `shared/site-config.js` → `counterUrl`.

## Optional: Seed Starting Total
In Cloudflare KV (`VISITS_KV`), add key `total` with any starting number (e.g. from your old site) if desired.
