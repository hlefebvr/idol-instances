// Shared helpers: page chrome, data loading, formatting.

const SITE = {
  title: "idol-instances",
  subtitle: "Robust optimization instance library",
  pages: [
    ["index.html", "Home"],
    ["instances.html", "Instances"],
    ["collections.html", "Collections"],
    ["format.html", "File format"],
    ["downloads.html", "Downloads"],
    ["about.html", "About"],
  ],
};

function renderChrome() {
  const here = location.pathname.split("/").pop() || "index.html";
  const header = document.createElement("header");
  header.className = "site";
  header.innerHTML = `<div class="inner">
      <a class="brand" href="index.html">${SITE.title} <span>· ${SITE.subtitle}</span></a>
      <nav>${SITE.pages.map(([href, label]) =>
        `<a href="${href}"${(here === href || (here === "instance.html" && href === "instances.html")) ? ' class="active"' : ""}>${label}</a>`).join("")}</nav>
    </div>`;
  document.body.prepend(header);

  const footer = document.createElement("footer");
  footer.className = "site";
  footer.innerHTML = `Instances in the <a href="format.html">idol file format</a> ·
    solve them with <a href="https://henrilefebvre.com/idol">idol</a> ·
    <a href="https://github.com/hlefebvr/idol-instances">source on GitHub</a> ·
    <span id="build-info"></span>`;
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
        info.innerHTML = `built ${index.meta.built} from <a href="${index.meta.repository}/commit/${index.meta.commit}">${String(index.meta.commit).slice(0, 7)}</a>`;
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

function classBadge(cls) {
  return `<span class="badge ${escapeHtml(cls)}">${escapeHtml(cls)}</span>`;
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
    .map(k => `<span class="badge" title="uncertainty in the ${UNC_TITLES[k]}">${UNC_LABELS[k]}</span>`).join(" ");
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

function provenanceBadge(p) {
  return `<span class="badge" title="${escapeHtml({
    exact: "Exactly the instances of the source paper",
    reproduced: "Generated following the generation process of the source paper",
    adapted: "Generated with a generation process adapted from the source paper",
  }[p] || p)}">${escapeHtml(PROVENANCE_SHORT[p] || p)}</span>`;
}

document.addEventListener("DOMContentLoaded", renderChrome);
