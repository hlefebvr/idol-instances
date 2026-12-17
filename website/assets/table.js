// Instance browser: filters, column masks, sorting, pagination, exports. State is kept in the URL hash.

const PAGE_SIZE = 100;

const kindCol = (key, letter, group, what) => ({
  key, label: letter, group, type: "num", kind: true,
  title: `${{ C: "continuous", B: "binary", I: "general integer" }[letter]} ${what}`,
});

const COLUMNS = [
  { key: "instance", label: "Instance", group: "Instance", type: "text", first: true,
    render: r => `<button type="button" class="set-toggle" data-id="${escapeHtml(r.id)}" title="one line per uncertainty set" aria-expanded="${OPEN.has(r.id)}">${OPEN.has(r.id) ? "▾" : "▸"}</button><a href="instance.html#${encodeURIComponent(r.collection + "/" + r.instance)}">${escapeHtml(r.instance)}</a>` },
  { key: "collection", label: "Collection", group: "Instance", type: "text", hidden: true },
  { key: "application", label: "App.", group: "Instance", type: "text", title: "application" },
  { key: "model", label: "Model", group: "Instance", type: "text" },
  { key: "class", label: "Class", group: "Instance", type: "text", render: r => classBadge(r.class) },

  { key: "n_x", label: "n<sub>x</sub>", group: "First stage", type: "num", title: "number of first-stage variables" },
  kindCol("n_x_c", "C", "First stage", "first-stage variables"),
  kindCol("n_x_b", "B", "First stage", "first-stage variables"),
  kindCol("n_x_i", "I", "First stage", "first-stage variables"),
  { key: "m_x", label: "m<sub>x</sub>", group: "First stage", type: "num", title: "number of first-stage constraints" },

  { key: "n_y", label: "n<sub>y</sub>", group: "Second stage", type: "num", title: "number of second-stage variables" },
  kindCol("n_y_c", "C", "Second stage", "second-stage variables"),
  kindCol("n_y_b", "B", "Second stage", "second-stage variables"),
  kindCol("n_y_i", "I", "Second stage", "second-stage variables"),
  { key: "m_y", label: "m<sub>y</sub>", group: "Second stage", type: "num", title: "number of second-stage constraints" },
  { key: "m_y_eq", label: "m<sub>y</sub><sup>=</sup>", group: "Second stage", type: "num", title: "number of second-stage equality constraints" },
  { key: "n_link", label: "n<sub>link</sub>", group: "Second stage", type: "num", hidden: true, title: "first-stage variables appearing in second-stage constraints" },
  { key: "nnz", label: "nnz", group: "Second stage", type: "num", hidden: true, title: "non-zeros of the constraint matrix (nominal)" },

  { key: "n_u", label: "n<sub>u</sub>", group: "Uncertainty", type: "num", title: "number of uncertain parameters" },
  kindCol("n_u_c", "C", "Uncertainty", "uncertain parameters"),
  kindCol("n_u_b", "B", "Uncertainty", "uncertain parameters"),
  kindCol("n_u_i", "I", "Uncertainty", "uncertain parameters"),
  { key: "m_u", label: "m<sub>u</sub>", group: "Uncertainty", type: "num", title: "number of constraints of the uncertainty set" },
  { key: "unc_in", label: "Enters", group: "Uncertainty", type: "text", sortable: false, title: "where the uncertain parameters enter the model",
    value: r => ["unc_obj", "unc_rhs", "unc_mat_x", "unc_mat_y"].filter(k => r[k]).map(k => UNC_LABELS[k]).join(" "),
    render: r => uncertaintyLocation(r) },
  { key: "unc_family", label: "Set", group: "Uncertainty", type: "text", render: r => fmtFamily(r),
    value: r => `${r.unc_family} ${fmtParams(r.unc_family, r.unc_params)}` },
  { key: "decision_dependent", label: "DD", group: "Uncertainty", type: "bool", title: "decision-dependent uncertainty set" },

  { key: "complete_recourse", label: "CR", group: "Properties", type: "bool", title: "complete recourse" },
  { key: "big_m", label: "Big-M", group: "Properties", type: "bool", title: "valid big-M values available for the KKT reformulation of the (continuous) second stage" },
  { key: "data_provenance", label: "Data", group: "Provenance", type: "text", hidden: true, title: "provenance of the nominal data", render: r => provenanceBadge("data", r.data_provenance) },
  { key: "uncertainty_provenance", label: "Sets", group: "Provenance", type: "text", hidden: true, title: "provenance of the uncertainty sets", render: r => provenanceBadge("uncertainty", r.uncertainty_provenance) },
  { key: "formulation", label: "Formulation", group: "Provenance", type: "text", hidden: true, title: "fidelity of the model to the source's formulation", render: r => provenanceBadge("formulation", r.formulation) },

  { key: "status", label: "Status", group: "Solution", type: "text" },
  { key: "best_objective", label: "Best obj.", group: "Solution", type: "text", sortable: false,
    title: "best known objective values, one per uncertainty set of the family (expand the row for details)",
    value: r => (r.best_objective || []).filter(x => x !== null).join(" "),
    render: r => !r.best_objective ? '<span class="na">–</span>'
      : r.sets.length === 1 ? escapeHtml(r.best_objective[0])
      : `${r.best_objective.filter(x => x !== null).length} / ${r.sets.length} known` },
];

const FILTER_LABELS = {
  q: "Search", class: "Class", application: "Application", collection: "Collection", unc_in: "Uncertainty",
  family: "Set", u_type: "Parameters", decision_dependent: "Decision-dependent", y_type: "Second stage",
  y_eq: "Second-stage equalities", complete_recourse: "Complete recourse", big_m: "Big-M", data_provenance: "Data", uncertainty_provenance: "Uncertainty sets", formulation: "Formulation", status: "Status",
};

const state = { sort: { key: "instance", dir: 1 }, page: 0, masks: {}, filters: {}, hidden: null };
const OPEN = new Set(); // ids of the expanded rows (one sub-row per uncertainty set)
let INDEX = null;
let FILTERED = [];
const form = () => document.getElementById("filters");

function colValue(col, r) {
  return col.value ? col.value(r) : r[col.key];
}

// ---------- masks ("<10", ">=5", "10-20", "=3", "!=0", comma = AND) ----------
function parseMask(text, type) {
  const parts = text.split(",").map(s => s.trim()).filter(Boolean);
  const tests = [];
  for (const part of parts) {
    if (type === "num") {
      let m;
      if ((m = part.match(/^(<=|>=|<|>|=|==|!=)\s*(-?\d*\.?\d+(?:e[+-]?\d+)?)$/i))) {
        const v = parseFloat(m[2]);
        const op = m[1];
        tests.push(x => x !== null && ({ "<": x < v, "<=": x <= v, ">": x > v, ">=": x >= v, "=": x === v, "==": x === v, "!=": x !== v })[op]);
      } else if ((m = part.match(/^(-?\d*\.?\d+)\s*-\s*(-?\d*\.?\d+)$/))) {
        const a = parseFloat(m[1]), b = parseFloat(m[2]);
        tests.push(x => x !== null && x >= a && x <= b);
      } else if (/^-?\d*\.?\d+$/.test(part)) {
        const v = parseFloat(part);
        tests.push(x => x === v);
      } else {
        return null;
      }
    } else if (type === "bool") {
      const t = part.toLowerCase();
      if (["yes", "y", "1", "true"].includes(t)) tests.push(x => x === true);
      else if (["no", "n", "0", "false"].includes(t)) tests.push(x => x === false);
      else if (["n/a", "na", "-"].includes(t)) tests.push(x => x === null);
      else return null;
    } else {
      const neg = part.startsWith("!");
      const needle = (neg ? part.slice(1) : part).toLowerCase();
      tests.push(x => String(x ?? "").toLowerCase().includes(needle) !== neg);
    }
  }
  return x => tests.every(t => t(x));
}

// ---------- panel filters ----------
const FILTERS = {
  q: (r, v) => `${r.instance} ${r.collection} ${r.model} ${r.application}`.toLowerCase().includes(v.toLowerCase()),
  class: (r, v) => r.class === v,
  application: (r, v) => r.application === v,
  collection: (r, v) => r.collection === v,
  unc_in: (r, v) => ({
    only_obj: r.unc_obj && !r.unc_rhs && !r.unc_mat_x && !r.unc_mat_y,
    only_rhs: !r.unc_obj && r.unc_rhs && !r.unc_mat_x && !r.unc_mat_y,
    only_mat_x: !r.unc_obj && !r.unc_rhs && r.unc_mat_x && !r.unc_mat_y,
    fixed_recourse: !r.unc_mat_y,
    obj: r.unc_obj, rhs: r.unc_rhs, mat_x: r.unc_mat_x, mat_y: r.unc_mat_y,
  })[v],
  family: (r, v) => v === "__other" ? !["budgeted", "box", "knapsack", "disruption_demand"].includes(r.unc_family) : r.unc_family === v,
  u_type: (r, v) => ({
    binary: r.n_u_b === r.n_u,
    integer: r.n_u_c === 0,
    continuous: r.n_u_c === r.n_u,
    mixed: r.n_u_c > 0 && r.n_u_c < r.n_u,
  })[v],
  decision_dependent: (r, v) => r.decision_dependent === (v === "yes"),
  y_type: (r, v) => r.n_y > 0 && ({
    continuous: r.n_y_c === r.n_y,
    binary: r.n_y_b === r.n_y,
    mixed: r.n_y_c > 0 && r.n_y_c < r.n_y,
    integer: r.n_y_c === 0,
  })[v],
  y_eq: (r, v) => (r.m_y_eq > 0) === (v === "yes"),
  complete_recourse: (r, v) => r.complete_recourse === (v === "yes"),
  big_m: (r, v) => r.big_m === (v === "yes"),
  data_provenance: (r, v) => r.data_provenance === v,
  uncertainty_provenance: (r, v) => r.uncertainty_provenance === v,
  formulation: (r, v) => r.formulation === v,
  status: (r, v) => r.status === v,
};

function visibleColumns() {
  return COLUMNS.filter(c => !state.hidden.has(c.key));
}

// ---------- URL state ----------
function saveState() {
  const params = new URLSearchParams();
  for (const [k, v] of Object.entries(state.filters)) if (v) params.set(k, v);
  for (const [k, v] of Object.entries(state.masks)) if (v) params.set(`m.${k}`, v);
  if (state.sort.key !== "instance" || state.sort.dir !== 1) params.set("sort", `${state.sort.dir < 0 ? "-" : ""}${state.sort.key}`);
  if (state.page) params.set("page", state.page + 1);
  const defaultHidden = COLUMNS.filter(c => c.hidden).map(c => c.key).sort().join(",");
  const hidden = [...state.hidden].sort().join(",");
  if (hidden !== defaultHidden) params.set("hide", hidden || "-");
  const hash = params.toString();
  history.replaceState(null, "", hash ? `#${hash}` : location.pathname);
}

function loadState() {
  const params = new URLSearchParams(location.hash.slice(1));
  state.hidden = new Set(COLUMNS.filter(c => c.hidden).map(c => c.key));
  for (const [k, v] of params) {
    if (k.startsWith("m.")) state.masks[k.slice(2)] = v;
    else if (k === "sort") state.sort = v.startsWith("-") ? { key: v.slice(1), dir: -1 } : { key: v, dir: 1 };
    else if (k === "page") state.page = Math.max(0, parseInt(v, 10) - 1 || 0);
    else if (k === "hide") state.hidden = new Set(v === "-" ? [] : v.split(","));
    else state.filters[k] = v;
  }
}

// ---------- rendering ----------
function groupStarts(cols) {
  const starts = new Set();
  let prev = null;
  cols.forEach((c, i) => { if (i > 0 && c.group !== prev) starts.add(c.key); prev = c.group; });
  return starts;
}

function cellClass(c, starts) {
  return [c.type !== "num" ? "text" : "", starts.has(c.key) ? "group-start" : "", c.kind ? "kind" : "", c.first ? "first" : ""].join(" ");
}

function renderHead() {
  const cols = visibleColumns();
  const starts = groupStarts(cols);
  const groups = [];
  for (const c of cols) {
    if (groups.length && groups[groups.length - 1].name === c.group) groups[groups.length - 1].span++;
    else groups.push({ name: c.group, span: 1, first: c.first });
  }
  const thead = document.querySelector("#table thead");
  thead.innerHTML =
    `<tr class="groups">${groups.map((g, i) => `<th colspan="${g.span}" class="${i ? "group-start" : ""}">${g.name}</th>`).join("")}</tr>` +
    `<tr class="heads">${cols.map(c => {
      const arrow = state.sort.key === c.key ? `<span class="arrow">${state.sort.dir > 0 ? "▲" : "▼"}</span>` : "";
      return `<th data-key="${c.key}" class="${cellClass(c, starts)}" title="${escapeHtml(c.title || "")}">${c.label}${arrow}</th>`;
    }).join("")}</tr>` +
    `<tr class="masks">${cols.map(c =>
      `<th class="${cellClass(c, starts)}"><input data-key="${c.key}" value="${escapeHtml(state.masks[c.key] || "")}" placeholder="${c.type === "num" ? "…" : c.type === "bool" ? "y/n" : "filter"}" aria-label="filter ${escapeHtml(c.key)}"></th>`).join("")}</tr>`;

  thead.querySelectorAll("tr.heads th").forEach(th => th.addEventListener("click", () => {
    const col = COLUMNS.find(c => c.key === th.dataset.key);
    if (col.sortable === false) return;
    state.sort = state.sort.key === col.key ? { key: col.key, dir: -state.sort.dir } : { key: col.key, dir: col.type === "num" ? -1 : 1 };
    state.page = 0;
    update(true);
  }));
  thead.querySelectorAll("tr.masks input").forEach(input => input.addEventListener("input", () => {
    state.masks[input.dataset.key] = input.value;
    state.page = 0;
    update(false);
  }));
}

function renderColumnMenu() {
  const menu = document.getElementById("column-menu");
  let html = "";
  let prev = null;
  for (const c of COLUMNS) {
    if (c.group !== prev) { html += `<div class="group">${c.group}</div>`; prev = c.group; }
    const label = c.kind ? `${c.label} <span class="hint">(${c.title})</span>` : c.label;
    html += `<label><input type="checkbox" data-key="${c.key}" ${state.hidden.has(c.key) ? "" : "checked"}> ${label}</label>`;
  }
  menu.innerHTML = html;
  menu.querySelectorAll("input").forEach(cb => cb.addEventListener("change", () => {
    if (cb.checked) state.hidden.delete(cb.dataset.key); else state.hidden.add(cb.dataset.key);
    update(true);
  }));
}

function applyFilters() {
  const tests = [];
  for (const [k, v] of Object.entries(state.filters)) if (v && FILTERS[k]) tests.push(r => FILTERS[k](r, v));
  for (const [k, v] of Object.entries(state.masks)) {
    if (!v) continue;
    const col = COLUMNS.find(c => c.key === k);
    if (!col) continue;
    const test = parseMask(v, col.type);
    const input = document.querySelector(`tr.masks input[data-key="${k}"]`);
    if (input) input.classList.toggle("invalid", !test);
    if (test) tests.push(r => test(colValue(col, r)));
  }
  FILTERED = INDEX.records.filter(r => tests.every(t => t(r)));

  const col = COLUMNS.find(c => c.key === state.sort.key) || COLUMNS[0];
  const dir = state.sort.dir;
  const collator = new Intl.Collator(undefined, { numeric: true });
  FILTERED.sort((a, b) => {
    const x = colValue(col, a), y = colValue(col, b);
    if (x === y) return collator.compare(a.instance, b.instance) || collator.compare(a.model, b.model);
    if (x === null || x === undefined) return 1;
    if (y === null || y === undefined) return -1;
    if (typeof x === "number" && typeof y === "number") return dir * (x - y);
    return dir * collator.compare(String(x), String(y));
  });
}

function renderBody() {
  const cols = visibleColumns();
  const starts = groupStarts(cols);
  const pages = Math.max(1, Math.ceil(FILTERED.length / PAGE_SIZE));
  state.page = Math.min(state.page, pages - 1);
  const slice = FILTERED.slice(state.page * PAGE_SIZE, (state.page + 1) * PAGE_SIZE);
  const tbody = document.querySelector("#table tbody");
  tbody.innerHTML = slice.length ? slice.map(r => `<tr>${cols.map(c => {
    const raw = r[c.key];
    const v = c.render ? c.render(r) : c.type === "bool" ? fmtBool(raw) : escapeHtml(raw);
    return `<td class="${cellClass(c, starts)}${c.kind && raw === 0 ? " zero" : ""}">${v}</td>`;
  }).join("")}</tr>${OPEN.has(r.id) ? setRows(r, cols.length) : ""}`).join("") : `<tr><td colspan="${cols.length}" class="empty text">No instance matches these filters.</td></tr>`;
  tbody.querySelectorAll(".set-toggle").forEach(b => b.addEventListener("click", () => {
    if (OPEN.has(b.dataset.id)) OPEN.delete(b.dataset.id); else OPEN.add(b.dataset.id);
    renderBody();
  }));

  const instances = new Set(FILTERED.map(r => `${r.collection}/${r.instance}`)).size;
  document.getElementById("count").innerHTML =
    `${FILTERED.length.toLocaleString()} rows <span class="muted">· ${instances.toLocaleString()} instances</span>`;

  const pager = document.getElementById("pager");
  const from = FILTERED.length ? state.page * PAGE_SIZE + 1 : 0;
  const to = Math.min(FILTERED.length, (state.page + 1) * PAGE_SIZE);
  pager.innerHTML = `<span class="hint" style="margin-right:auto">${from}–${to} of ${FILTERED.length.toLocaleString()}</span>` + (pages > 1 ? `
    <button class="small" data-p="0" ${state.page === 0 ? "disabled" : ""}>«</button>
    <button class="small" data-p="${state.page - 1}" ${state.page === 0 ? "disabled" : ""}>‹</button>
    <span class="hint">page ${state.page + 1} / ${pages}</span>
    <button class="small" data-p="${state.page + 1}" ${state.page >= pages - 1 ? "disabled" : ""}>›</button>
    <button class="small" data-p="${pages - 1}" ${state.page >= pages - 1 ? "disabled" : ""}>»</button>` : "");
  pager.querySelectorAll("button").forEach(b => b.addEventListener("click", () => {
    state.page = parseInt(b.dataset.p, 10);
    update(false);
    document.querySelector(".table-scroll").scrollTop = 0;
  }));
}

// sub-row of an expanded row: one line per uncertainty set of the family
function setRows(r, span) {
  const lines = r.sets.map(([param, status, objective, origin]) => `<tr>
      <td>${escapeHtml(r.unc_family)} ${param === null ? "" : `<span class="hint">${escapeHtml(paramLabel(r.unc_family, param))}</span>`}</td>
      <td>${escapeHtml(status)}</td>
      <td class="num">${objective ?? '<span class="na">–</span>'}</td>
      <td>${origin ? provenanceBadge("origin", origin) : ""}</td></tr>`).join("");
  return `<tr class="sub"><td colspan="${span}" class="text"><table class="sets">
    <thead><tr><th>Uncertainty set</th><th>Status</th><th>Best objective</th><th>Origin</th></tr></thead>
    <tbody>${lines}</tbody></table></td></tr>`;
}

function renderChips() {
  const chips = [];
  for (const [k, v] of Object.entries(state.filters)) {
    if (!v) continue;
    const el = form().elements[k];
    const opt = el && el.tagName === "SELECT" ? [...el.options].find(o => o.value === v) : null;
    const text = opt ? opt.text : v;
    chips.push({ label: `${FILTER_LABELS[k] || k}: ${text}`, clear: () => { state.filters[k] = ""; syncForm(); } });
  }
  for (const [k, v] of Object.entries(state.masks)) {
    if (!v) continue;
    const col = COLUMNS.find(c => c.key === k);
    const name = col ? col.label.replace(/<[^>]+>/g, "") : k;
    chips.push({ label: `${col && col.kind ? `${col.group} ` : ""}${name} ${v}`, clear: () => { state.masks[k] = ""; renderHead(); } });
  }
  const box = document.getElementById("chips");
  box.innerHTML = chips.map((c, i) => `<span class="chip">${escapeHtml(c.label)}<button type="button" data-i="${i}" aria-label="remove">×</button></span>`).join("");
  box.querySelectorAll("button").forEach(b => b.addEventListener("click", () => {
    chips[+b.dataset.i].clear();
    state.page = 0;
    update(false);
  }));
}

function syncForm() {
  for (const el of form().elements) {
    if (!el.name) continue;
    el.value = state.filters[el.name] || "";
    el.closest(".field")?.classList.toggle("active", !!el.value);
    const seg = el.parentElement.querySelector(".seg");
    if (seg) seg.querySelectorAll("button").forEach(b => b.classList.toggle("on", b.dataset.v === el.value));
  }
}

function update(rebuildHead) {
  if (rebuildHead) { renderHead(); renderColumnMenu(); }
  applyFilters();
  renderBody();
  renderChips();
  syncForm();
  saveState();
}

// ---------- exports ----------
function exportCsv() {
  const cols = INDEX.columns.filter(c => c !== "id");
  const quote = v => {
    const s = Array.isArray(v) ? v.map(x => Array.isArray(x) ? `[${x.join(";")}]` : x).join(";") : (v ?? "");
    return /[",\n]/.test(String(s)) ? `"${String(s).replace(/"/g, '""')}"` : String(s);
  };
  const lines = [cols.join(",")].concat(FILTERED.map(r => cols.map(c => quote(r[c])).join(",")));
  download("robust-instances.csv", lines.join("\n") + "\n", "text/csv");
}

function exportScript() {
  const instances = [...new Set(FILTERED.map(r => `${r.collection}/${r.instance}`))].sort();
  loadInstances().then(details => {
    download("download-instances.sh", instanceScript(INDEX.meta, instances, details, location.href), "text/x-shellscript");
  });
}

// ---------- init ----------
function buildSegments() {
  for (const select of form().querySelectorAll("select.seg-source")) {
    select.hidden = true;
    const seg = document.createElement("div");
    seg.className = "seg";
    seg.innerHTML = [...select.options].map(o => `<button type="button" data-v="${escapeHtml(o.value)}">${escapeHtml(o.text)}</button>`).join("");
    select.after(seg);
    seg.querySelectorAll("button").forEach(b => b.addEventListener("click", () => {
      state.filters[select.name] = b.dataset.v;
      state.page = 0;
      update(false);
    }));
  }
}

loadIndex().then(index => {
  INDEX = index;
  loadState();

  const f = form();
  const fill = (name, values) => {
    const select = f.elements[name];
    for (const v of values) select.insertAdjacentHTML("beforeend", `<option value="${escapeHtml(v)}">${escapeHtml(v)}</option>`);
  };
  fill("application", [...new Set(index.records.map(r => r.application))].sort());
  fill("collection", index.collections.map(c => c.name));
  buildSegments();

  for (const el of f.elements) {
    if (!el.name) continue;
    el.addEventListener(el.tagName === "SELECT" ? "change" : "input", () => {
      state.filters[el.name] = el.value;
      state.page = 0;
      update(false);
    });
  }
  f.addEventListener("submit", e => e.preventDefault());
  document.getElementById("reset").addEventListener("click", () => {
    state.filters = {}; state.masks = {}; state.page = 0;
    update(true);
  });
  document.getElementById("export-csv").addEventListener("click", exportCsv);
  document.getElementById("export-sh").addEventListener("click", exportScript);

  update(true);
});
