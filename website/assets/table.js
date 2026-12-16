// Instance browser: filters, column masks, sorting, pagination, exports. State is kept in the URL hash.

const PAGE_SIZE = 100;

const COLUMNS = [
  { key: "instance", label: "Instance", group: "Instance", type: "text",
    render: r => `<a href="instance.html#${encodeURIComponent(r.collection + "/" + r.instance)}">${escapeHtml(r.instance)}</a>` },
  { key: "collection", label: "Collection", group: "Instance", type: "text", hidden: true },
  { key: "application", label: "App.", group: "Instance", type: "text", title: "application" },
  { key: "model", label: "Model", group: "Instance", type: "text" },
  { key: "class", label: "Class", group: "Instance", type: "text", render: r => classBadge(r.class) },

  { key: "n_x", label: "n<sub>x</sub>", group: "First stage", type: "num", title: "number of first-stage variables" },
  { key: "n_x_c", label: "C", group: "First stage", type: "num", hidden: true, title: "continuous first-stage variables" },
  { key: "n_x_b", label: "B", group: "First stage", type: "num", hidden: true, title: "binary first-stage variables" },
  { key: "n_x_i", label: "I", group: "First stage", type: "num", hidden: true, title: "general integer first-stage variables" },
  { key: "m_x", label: "m<sub>x</sub>", group: "First stage", type: "num", title: "number of first-stage constraints" },

  { key: "n_y", label: "n<sub>y</sub>", group: "Second stage", type: "num", title: "number of second-stage variables" },
  { key: "n_y_c", label: "C", group: "Second stage", type: "num", title: "continuous second-stage variables" },
  { key: "n_y_b", label: "B", group: "Second stage", type: "num", title: "binary second-stage variables" },
  { key: "n_y_i", label: "I", group: "Second stage", type: "num", title: "general integer second-stage variables" },
  { key: "m_y", label: "m<sub>y</sub>", group: "Second stage", type: "num", title: "number of second-stage constraints" },
  { key: "m_y_eq", label: "m<sub>y</sub><sup>=</sup>", group: "Second stage", type: "num", title: "number of second-stage equality constraints" },
  { key: "n_link", label: "n<sub>link</sub>", group: "Second stage", type: "num", hidden: true, title: "first-stage variables appearing in second-stage constraints" },
  { key: "nnz", label: "nnz", group: "Second stage", type: "num", hidden: true, title: "non-zeros of the constraint matrix (nominal)" },

  { key: "unc_in", label: "Enters", group: "Uncertainty", type: "text", sortable: false, title: "where the uncertain parameters enter the model",
    value: r => ["unc_obj", "unc_rhs", "unc_mat_x", "unc_mat_y"].filter(k => r[k]).map(k => UNC_LABELS[k]).join(" "),
    render: r => uncertaintyLocation(r) },
  { key: "unc_family", label: "Set", group: "Uncertainty", type: "text", render: r => fmtFamily(r),
    value: r => `${r.unc_family} ${fmtParams(r.unc_family, r.unc_params)}` },
  { key: "n_u", label: "n<sub>u</sub>", group: "Uncertainty", type: "num", title: "number of uncertain parameters" },
  { key: "n_u_c", label: "C", group: "Uncertainty", type: "num", hidden: true, title: "continuous uncertain parameters" },
  { key: "n_u_b", label: "B", group: "Uncertainty", type: "num", hidden: true, title: "binary uncertain parameters" },
  { key: "n_u_i", label: "I", group: "Uncertainty", type: "num", hidden: true, title: "general integer uncertain parameters" },
  { key: "m_u", label: "m<sub>u</sub>", group: "Uncertainty", type: "num", title: "number of constraints of the uncertainty set" },
  { key: "decision_dependent", label: "DD", group: "Uncertainty", type: "bool", title: "decision-dependent uncertainty set" },

  { key: "complete_recourse", label: "CR", group: "Properties", type: "bool", title: "complete recourse" },
  { key: "big_m", label: "Big-M", group: "Properties", type: "bool", title: "valid big-M values available for the KKT reformulation of the (continuous) second stage" },
  { key: "provenance", label: "Provenance", group: "Properties", type: "text", hidden: true, render: r => provenanceBadge(r.provenance) },

  { key: "status", label: "Status", group: "Solution", type: "text" },
  { key: "best_objective", label: "Best obj.", group: "Solution", type: "text", sortable: false,
    value: r => (r.best_objective || []).filter(x => x !== null).join(" "),
    render: r => r.best_objective ? r.best_objective.map(x => x === null ? "–" : x).join(", ") : '<span class="na">–</span>' },
];

const state = { sort: { key: "instance", dir: 1 }, page: 0, masks: {}, filters: {}, hidden: null };
let INDEX = null;
let FILTERED = [];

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
      } else if ((m = part.match(/^-?\d*\.?\d+$/))) {
        const v = parseFloat(part);
        tests.push(x => x === v);
      } else {
        return null; // invalid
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

// ---------- top filters ----------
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
  family: (r, v) => v === "__other" ? !["budgeted", "box"].includes(r.unc_family) : r.unc_family === v,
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
  provenance: (r, v) => r.provenance === v,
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
function renderHead() {
  const cols = visibleColumns();
  const groups = [];
  for (const c of cols) {
    if (groups.length && groups[groups.length - 1].name === c.group) groups[groups.length - 1].span++;
    else groups.push({ name: c.group, span: 1 });
  }
  const thead = document.querySelector("#table thead");
  let first = new Set();
  let prev = null;
  for (const c of cols) { if (c.group !== prev) first.add(c.key); prev = c.group; }
  thead.innerHTML =
    `<tr class="groups">${groups.map((g, i) => `<th colspan="${g.span}" class="${i ? "group-start" : ""}">${g.name}</th>`).join("")}</tr>` +
    `<tr class="heads">${cols.map(c => {
      const arrow = state.sort.key === c.key ? `<span class="arrow">${state.sort.dir > 0 ? "▲" : "▼"}</span>` : "";
      return `<th data-key="${c.key}" class="${c.type !== "num" ? "text" : ""} ${first.has(c.key) && c !== cols[0] ? "group-start" : ""}" title="${escapeHtml(c.title || "")}">${c.label} ${arrow}</th>`;
    }).join("")}</tr>` +
    `<tr class="masks">${cols.map(c =>
      `<th class="${first.has(c.key) && c !== cols[0] ? "group-start" : ""}"><input data-key="${c.key}" value="${escapeHtml(state.masks[c.key] || "")}" placeholder="${c.type === "num" ? "e.g. >10" : c.type === "bool" ? "yes/no" : "filter"}"></th>`).join("")}</tr>`;

  thead.querySelectorAll("tr.heads th").forEach(th => th.addEventListener("click", () => {
    const col = COLUMNS.find(c => c.key === th.dataset.key);
    if (col.sortable === false) return;
    state.sort = state.sort.key === col.key ? { key: col.key, dir: -state.sort.dir } : { key: col.key, dir: 1 };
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
  menu.innerHTML = COLUMNS.map(c =>
    `<label><input type="checkbox" data-key="${c.key}" ${state.hidden.has(c.key) ? "" : "checked"}> ${c.group}: ${c.label}</label>`).join("");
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
    if (input) input.style.borderColor = test ? "" : "#c53030";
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
  let first = new Set(); let prev = null;
  for (const c of cols) { if (c.group !== prev) first.add(c.key); prev = c.group; }
  const pages = Math.max(1, Math.ceil(FILTERED.length / PAGE_SIZE));
  state.page = Math.min(state.page, pages - 1);
  const slice = FILTERED.slice(state.page * PAGE_SIZE, (state.page + 1) * PAGE_SIZE);
  document.querySelector("#table tbody").innerHTML = slice.map(r => `<tr>${cols.map(c => {
    const v = c.render ? c.render(r) : c.type === "bool" ? fmtBool(r[c.key]) : escapeHtml(r[c.key]);
    return `<td class="${c.type !== "num" ? "text" : ""} ${first.has(c.key) && c !== cols[0] ? "group-start" : ""}">${v}</td>`;
  }).join("")}</tr>`).join("");

  const instances = new Set(FILTERED.map(r => `${r.collection}/${r.instance}`)).size;
  document.getElementById("count").textContent =
    `${FILTERED.length.toLocaleString()} rows (${instances.toLocaleString()} instances) out of ${INDEX.records.length.toLocaleString()}`;

  const pager = document.getElementById("pager");
  pager.innerHTML = pages > 1 ? `
    <button data-p="0" ${state.page === 0 ? "disabled" : ""}>«</button>
    <button data-p="${state.page - 1}" ${state.page === 0 ? "disabled" : ""}>‹</button>
    <span class="hint">page ${state.page + 1} / ${pages}</span>
    <button data-p="${state.page + 1}" ${state.page >= pages - 1 ? "disabled" : ""}>›</button>
    <button data-p="${pages - 1}" ${state.page >= pages - 1 ? "disabled" : ""}>»</button>` : "";
  pager.querySelectorAll("button").forEach(b => b.addEventListener("click", () => {
    state.page = parseInt(b.dataset.p, 10);
    update(false);
    window.scrollTo({ top: document.getElementById("table").offsetTop - 80 });
  }));
}

function update(rebuildHead) {
  if (rebuildHead) { renderHead(); renderColumnMenu(); }
  applyFilters();
  renderBody();
  saveState();
}

// ---------- exports ----------
function download(name, text, type) {
  const blob = new Blob([text], { type });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(blob);
  a.download = name;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
}

function exportCsv() {
  const cols = INDEX.columns.filter(c => c !== "id");
  const quote = v => {
    const s = Array.isArray(v) ? v.map(x => Array.isArray(x) ? `[${x.join(";")}]` : x).join(";") : (v ?? "");
    return /[",\n]/.test(String(s)) ? `"${String(s).replace(/"/g, '""')}"` : String(s);
  };
  const lines = [cols.join(",")].concat(FILTERED.map(r => cols.map(c => quote(r[c])).join(",")));
  download("idol-instances.csv", lines.join("\n") + "\n", "text/csv");
}

function exportScript() {
  const base = new URL("downloads/instances/", location.href).href;
  const instances = [...new Set(FILTERED.map(r => `${r.collection}/${r.instance}`))].sort();
  const lines = [
    "#!/bin/sh",
    `# ${instances.length} instances selected on ${location.href}`,
    "# Each archive contains all the models and uncertainty sets of an instance.",
    "set -e",
    ...instances.map(id => {
      const [coll, inst] = id.split("/");
      return `mkdir -p '${coll}' && curl -fsSL '${base}${coll}/${encodeURIComponent(inst)}.zip' -o '${coll}/${inst}.zip' && unzip -oq '${coll}/${inst}.zip' -d '${coll}' && rm '${coll}/${inst}.zip'`;
    }),
  ];
  download("download-instances.sh", lines.join("\n") + "\n", "text/x-shellscript");
}

// ---------- init ----------
loadIndex().then(index => {
  INDEX = index;
  loadState();

  const form = document.getElementById("filters");
  const fill = (name, values, label = v => v) => {
    const select = form.elements[name];
    for (const v of values) select.insertAdjacentHTML("beforeend", `<option value="${escapeHtml(v)}">${escapeHtml(label(v))}</option>`);
  };
  fill("application", [...new Set(index.records.map(r => r.application))].sort());
  fill("collection", index.collections.map(c => c.name));

  for (const el of form.elements) {
    if (state.filters[el.name]) el.value = state.filters[el.name];
    el.addEventListener(el.tagName === "SELECT" ? "change" : "input", () => {
      state.filters[el.name] = el.value;
      state.page = 0;
      update(false);
    });
  }
  document.getElementById("reset").addEventListener("click", () => {
    state.filters = {}; state.masks = {}; state.page = 0;
    form.reset();
    update(true);
  });
  document.getElementById("export-csv").addEventListener("click", exportCsv);
  document.getElementById("export-sh").addEventListener("click", exportScript);

  update(true);
});
