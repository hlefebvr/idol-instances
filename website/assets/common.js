// Shared helpers: page chrome, data loading, formatting.

const SITE = {
  name: "Robust Instance Library",
  repository: "https://github.com/hlefebvr/idol-instances",
  pages: [
    ["index.html", "Home"],
    ["instances.html", "Instances"],
    ["collections.html", "Collections"],
    ["format.html", "File format"],
    ["downloads.html", "Downloads"],
    ["about.html", "About"],
  ],
};

const LOGO = `<svg width="26" height="26" viewBox="0 0 32 32" aria-hidden="true">
  <rect x="1" y="1" width="30" height="30" rx="8" fill="#2f42ff"/>
  <path d="M16 6.5 24.5 11.4v9.2L16 25.5 7.5 20.6v-9.2z" fill="none" stroke="#fff" stroke-width="2" stroke-linejoin="round"/>
  <circle cx="16" cy="16" r="2.6" fill="#fff"/>
</svg>`;

const GITHUB_ICON = `<svg width="16" height="16" viewBox="0 0 24 24" fill="currentColor" aria-hidden="true"><path d="M12 .5a11.5 11.5 0 0 0-3.64 22.41c.58.1.79-.25.79-.56v-2c-3.2.7-3.88-1.37-3.88-1.37-.53-1.33-1.28-1.69-1.28-1.69-1.05-.71.08-.7.08-.7 1.16.08 1.77 1.19 1.77 1.19 1.03 1.77 2.7 1.26 3.36.96.1-.75.4-1.26.73-1.55-2.55-.29-5.24-1.28-5.24-5.69 0-1.26.45-2.29 1.19-3.1-.12-.29-.52-1.46.11-3.05 0 0 .97-.31 3.17 1.18a11 11 0 0 1 5.78 0c2.2-1.49 3.17-1.18 3.17-1.18.63 1.59.23 2.76.11 3.05.74.81 1.19 1.84 1.19 3.1 0 4.42-2.7 5.39-5.26 5.68.41.36.78 1.06.78 2.14v3.17c0 .31.21.67.8.56A11.5 11.5 0 0 0 12 .5z"/></svg>`;

(function loadFonts() {
  const pre1 = Object.assign(document.createElement("link"), { rel: "preconnect", href: "https://fonts.googleapis.com" });
  const pre2 = Object.assign(document.createElement("link"), { rel: "preconnect", href: "https://fonts.gstatic.com", crossOrigin: "" });
  const css = Object.assign(document.createElement("link"), {
    rel: "stylesheet",
    href: "https://fonts.googleapis.com/css2?family=Inter:opsz,wght@14..32,400..800&family=JetBrains+Mono:wght@400;500&display=swap",
  });
  document.head.append(pre1, pre2, css);
  const icon = Object.assign(document.createElement("link"), {
    rel: "icon", type: "image/svg+xml",
    href: "data:image/svg+xml," + encodeURIComponent(LOGO.replace('width="26" height="26" ', 'xmlns="http://www.w3.org/2000/svg" ')),
  });
  document.head.append(icon);
})();

function renderChrome() {
  const here = location.pathname.split("/").pop() || "index.html";
  const active = href => here === href || (here === "instance.html" && href === "instances.html");
  const header = document.createElement("header");
  header.className = "site";
  header.innerHTML = `<div class="inner">
      <a class="brand" href="index.html">${LOGO}<span>${SITE.name}</span></a>
      <nav>${SITE.pages.map(([href, label]) => `<a href="${href}"${active(href) ? ' class="active"' : ""}>${label}</a>`).join("")}</nav>
      <a class="gh" href="${SITE.repository}">${GITHUB_ICON}<span>GitHub</span></a>
    </div>`;
  document.body.prepend(header);

  const footer = document.createElement("footer");
  footer.className = "site";
  footer.innerHTML = `<div class="inner">
      <span>${SITE.name} · static, two-stage and wait-and-see robust optimization instances</span>
      <span id="build-info"></span>
    </div>`;
  document.body.append(footer);
}

let _indexPromise = null;
function loadIndex() {
  if (!_indexPromise) {
    _indexPromise = fetch("data/index.json").then(r => r.json()).then(index => {
      const c = index.columns;
      index.records = index.rows.map(row => Object.fromEntries(c.map((name, i) => [name, row[i]])));
      index.collectionsByName = Object.fromEntries(index.collections.map(x => [x.name, x]));
      const info = document.getElementById("build-info");
      if (info && index.meta) {
        info.innerHTML = `Built ${index.meta.built} from <a href="${index.meta.repository}/commit/${index.meta.commit}">${String(index.meta.commit).slice(0, 7)}</a>`;
      }
      return index;
    });
  }
  return _indexPromise;
}

function loadInstances() {
  return fetch("data/instances.json").then(r => r.json());
}

function escapeHtml(s) {
  return String(s ?? "").replace(/[&<>"']/g, ch => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[ch]));
}

function fmtBool(v) {
  if (v === null || v === undefined) return '<span class="na">n/a</span>';
  return v ? '<span class="yes">yes</span>' : '<span class="no">no</span>';
}

function fmtBytes(n) {
  if (n == null) return "";
  const units = ["B", "KB", "MB", "GB"];
  let i = 0;
  while (n >= 1024 && i < units.length - 1) { n /= 1024; i++; }
  return `${n.toFixed(i ? 1 : 0)} ${units[i]}`;
}

const CLASS_LABELS = { "static": "static", "two-stage": "two-stage", "wait-and-see": "wait-and-see" };
function classBadge(cls) {
  return `<span class="badge ${escapeHtml(cls)}">${escapeHtml(CLASS_LABELS[cls] || cls)}</span>`;
}

const UNC_LABELS = { unc_obj: "OBJ", unc_rhs: "RHS", unc_mat_x: "TECH", unc_mat_y: "REC" };
const UNC_TITLES = {
  unc_obj: "objective function",
  unc_rhs: "right-hand side",
  unc_mat_x: "technology matrix (coefficients of first-stage variables)",
  unc_mat_y: "recourse matrix (coefficients of second-stage variables)",
};

function uncertaintyLocation(r) {
  return Object.keys(UNC_LABELS).filter(k => r[k])
    .map(k => `<span class="badge unc" title="uncertainty in the ${UNC_TITLES[k]}">${UNC_LABELS[k]}</span>`).join(" ");
}

function fmtParams(family, params) {
  if (!params || params.length === 0) return "";
  if (family === "budgeted") return `Γ ∈ {${params.join(", ")}}`;
  if (family === "box") return params.map(([l, u]) => `[${l}, ${u}]`).join(", ");
  return params.join(", ");
}

function fmtFamily(r) {
  const p = fmtParams(r.unc_family, r.unc_params);
  return `${escapeHtml(r.unc_family)}${p ? ` <span class="hint">${escapeHtml(p)}</span>` : ""}`;
}

function formatReference(ref) {
  const link = ref.doi ? `https://doi.org/${ref.doi}` : (ref.url || "");
  const title = link ? `<a href="${escapeHtml(link)}">${escapeHtml(ref.title)}</a>` : escapeHtml(ref.title);
  return `${escapeHtml(ref.authors)} (${escapeHtml(ref.year)}). ${title}. <em>${escapeHtml(ref.venue || "")}</em>.`;
}

const PROVENANCE_SHORT = { exact: "exact instances", reproduced: "same generator", adapted: "adapted generator" };
const PROVENANCE_LONG = {
  exact: "Exactly the instances of the source paper",
  reproduced: "Generated following the generation process of the source paper",
  adapted: "Generated with a generation process adapted from the source paper",
};

function provenanceBadge(p) {
  return `<span class="badge prov" title="${escapeHtml(PROVENANCE_LONG[p] || p)}">${escapeHtml(PROVENANCE_SHORT[p] || p)}</span>`;
}

// "10 · 4C 6B" style breakdown used on cards
function kindPills(c, b, i) {
  return [["C", c], ["B", b], ["I", i]]
    .map(([k, v]) => `<span class="kind-pill${v ? "" : " zero"}" title="${{ C: "continuous", B: "binary", I: "general integer" }[k]}">${v} ${k}</span>`).join("");
}

document.addEventListener("DOMContentLoaded", renderChrome);
