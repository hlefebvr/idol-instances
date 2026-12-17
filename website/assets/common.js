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

const LOGO = `<img src="assets/img/logo.svg" width="32" height="32" alt="" style="display:block">`;

const GITHUB_ICON = `<svg width="16" height="16" viewBox="0 0 24 24" fill="currentColor" aria-hidden="true"><path d="M12 .5a11.5 11.5 0 0 0-3.64 22.41c.58.1.79-.25.79-.56v-2c-3.2.7-3.88-1.37-3.88-1.37-.53-1.33-1.28-1.69-1.28-1.69-1.05-.71.08-.7.08-.7 1.16.08 1.77 1.19 1.77 1.19 1.03 1.77 2.7 1.26 3.36.96.1-.75.4-1.26.73-1.55-2.55-.29-5.24-1.28-5.24-5.69 0-1.26.45-2.29 1.19-3.1-.12-.29-.52-1.46.11-3.05 0 0 .97-.31 3.17 1.18a11 11 0 0 1 5.78 0c2.2-1.49 3.17-1.18 3.17-1.18.63 1.59.23 2.76.11 3.05.74.81 1.19 1.84 1.19 3.1 0 4.42-2.7 5.39-5.26 5.68.41.36.78 1.06.78 2.14v3.17c0 .31.21.67.8.56A11.5 11.5 0 0 0 12 .5z"/></svg>`;

(function loadFonts() {
  const pre1 = Object.assign(document.createElement("link"), { rel: "preconnect", href: "https://fonts.googleapis.com" });
  const pre2 = Object.assign(document.createElement("link"), { rel: "preconnect", href: "https://fonts.gstatic.com", crossOrigin: "" });
  const css = Object.assign(document.createElement("link"), {
    rel: "stylesheet",
    href: "https://fonts.googleapis.com/css2?family=Inter:opsz,wght@14..32,400..800&family=JetBrains+Mono:wght@400;500&display=swap",
  });
  document.head.append(pre1, pre2, css);
  const icon = Object.assign(document.createElement("link"), { rel: "icon", type: "image/svg+xml", href: "assets/img/logo.svg" });
  document.head.append(icon);
})();

function renderChrome() {
  const here = location.pathname.split("/").pop() || "index.html";
  const active = href => here === href || (here === "instance.html" && href === "instances.html")
    || (here === "collection.html" && href === "collections.html");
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

function download(name, text, type) {
  const blob = new Blob([text], { type });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(blob);
  a.download = name;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
}

// Shell script fetching the files of the given instances ("collection/instance") from the raw sources
// of the commit the site was built from; the files of an instance go to <collection>/<instance>/.
function instanceScript(meta, ids, details, origin) {
  const quote = s => `'${String(s).replace(/'/g, "'\\''")}'`;
  const lines = [
    "#!/bin/sh",
    `# ${ids.length} instance(s) selected on ${origin}`,
    `# Files of commit ${meta.commit} of ${meta.repository}`,
    "set -e",
  ];
  for (const id of ids) {
    for (const f of (details[id] && details[id].files) || []) {
      const path = `${id}/${f}`;
      const url = `${meta.raw_url}/${path.split("/").map(encodeURIComponent).join("/")}`;
      lines.push(`curl -fsSL --create-dirs -o ${quote(path)} ${quote(url)}`);
    }
  }
  return lines.join("\n") + "\n";
}

// Markdown with GitHub-flavoured math: ```math blocks become display math, $$...$$ and $...$ are kept for KaTeX.
function renderMarkdown(md) {
  const blocks = [];
  const protect = s => { blocks.push(s); return `@@MATH${blocks.length - 1}@@`; };
  md = md.replace(/```math\n([\s\S]*?)```/g, (_, m) => protect(`$$${m}$$`))
         .replace(/\$\$([\s\S]*?)\$\$/g, (all) => protect(all))
         .replace(/\$([^$\n]+?)\$/g, (all) => protect(all));
  const html = window.marked ? marked.parse(md) : `<pre>${escapeHtml(md)}</pre>`;
  return html.replace(/@@MATH(\d+)@@/g, (_, i) => escapeHtml(blocks[+i]));
}

// Typeset the $...$ and $$...$$ of an element with KaTeX (pages that load it).
function renderMath(el) {
  if (el && window.renderMathInElement) {
    renderMathInElement(el, {
      delimiters: [{ left: "$$", right: "$$", display: true }, { left: "$", right: "$", display: false }],
      throwOnError: false,
    });
  }
}

function collectionUrl(name) { return `collection.html#${encodeURIComponent(name)}`; }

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
  if (family === "box") return params.map(([l, u]) => `[${l}, ${u}]`).join(", ");
  if (params.every(Array.isArray)) return `(Γ, Δ) ∈ {${params.map(p => `(${p.join(", ")})`).join(", ")}}`;
  return `Γ ∈ {${params.join(", ")}}`;
}

// Label of one uncertainty set of a family, from its parameter(s).
function paramLabel(family, p) {
  if (p === null || p === undefined) return "";
  if (family === "box") return `[${p[0]}, ${p[1]}]`;
  if (Array.isArray(p)) return `(Γ, Δ) = (${p.join(", ")})`;
  return `Γ = ${p}`;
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

// Provenance metadata (see format.html#provenance): [short label, long description] per value
const PROVENANCE = {
  data: {
    original: ["original data", "Nominal data of the source (the source's files or data)"],
    regenerated: ["source generator", "Nominal data produced with the source's own generator"],
    new: ["new data", "Nominal data newly generated following the source's description"],
  },
  uncertainty: {
    original: ["original sets", "Exactly the uncertainty sets of the source's experiments"],
    extended: ["extended sets", "The source's uncertainty sets, plus sets added by the library"],
    adapted: ["adapted sets", "Uncertainty sets that differ from the source's"],
  },
  formulation: {
    original: ["original", "The formulation of the source"],
    equivalent: ["equivalent", "An exact reformulation of the source's formulation (possibly identical)"],
    adapted: ["adapted", "A modified problem derived from the source"],
  },
  origin: {
    "imported": ["imported", "Reported in the source publication"],
    "imported, verified": ["imported, verified", "Reported in the source publication and recomputed independently"],
    "computed": ["computed", "Computed by this project with an exact method"],
  },
};

function provenanceLabel(kind, value) { return (PROVENANCE[kind][value] || [value || "–"])[0]; }
function provenanceLong(kind, value) { return (PROVENANCE[kind][value] || [, value || "–"])[1]; }

function provenanceBadge(kind, value) {
  return `<span class="badge prov" title="${escapeHtml(provenanceLong(kind, value))}">${escapeHtml(provenanceLabel(kind, value))}</span>`;
}

// badges of a collection: nominal data and uncertainty sets
function provenanceBadges(c) {
  return provenanceBadge("data", c.data_provenance) + " " + provenanceBadge("uncertainty", c.uncertainty_provenance);
}

// "Provenance" entry of a description list
function provenanceDetails(c) {
  return `${escapeHtml(provenanceLong("data", c.data_provenance))}. ${escapeHtml(provenanceLong("uncertainty", c.uncertainty_provenance))}.
    <span class="hint">${escapeHtml(c.provenance_note)}</span>`;
}

// "10 · 4C 6B" style breakdown used on cards
function kindPills(c, b, i) {
  return [["C", c], ["B", b], ["I", i]]
    .map(([k, v]) => `<span class="kind-pill${v ? "" : " zero"}" title="${{ C: "continuous", B: "binary", I: "general integer" }[k]}">${v} ${k}</span>`).join("");
}

document.addEventListener("DOMContentLoaded", renderChrome);
