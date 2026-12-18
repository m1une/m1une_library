import { normalize, prepareIndex, search } from "./search-engine.js";

const dialog = document.querySelector("#library-search");
const launcher = document.querySelector("#library-search-open");
const input = dialog.querySelector("input");
const results = dialog.querySelector("#search-results");
const status = dialog.querySelector(".search-status");
const historyKey = "m1une.recent";
let index, loading, previousFocus;
let selected = -1;
let hits = [];
let pattern;
const batchSize = 16;

function recentPaths() {
    try {
        const paths = JSON.parse(localStorage.getItem(historyKey));
        if (Array.isArray(paths)) return paths;
    } catch { /* Storage may be unavailable in private browsing. */ }
    return [];
}

function remember(path) {
    try {
        const paths = [path, ...recentPaths().filter(p => p !== path)];
        localStorage.setItem(historyKey, JSON.stringify(paths.slice(0, 10)));
    } catch { /* Search works without persistent history. */ }
}

async function load() {
    if (index || loading) return;
    loading = true;
    status.textContent = "Loading libraries…";
    try {
        const response = await fetch(dialog.dataset.index);
        if (!response.ok) throw new Error(response.status);
        index = prepareIndex(await response.json());
        if (index.some(item => item.entry.path === dialog.dataset.page)) remember(dialog.dataset.page);
        if (dialog.open) render();
    } catch {
        status.textContent = "Could not load libraries. Close and reopen to retry.";
    } finally {
        loading = false;
    }
}

function select(i) {
    if (i >= results.childElementCount) appendRows(i + batchSize);
    if (selected !== -1) results.children[selected].setAttribute("aria-selected", "false");
    selected = i;
    const row = results.children[i];
    row.setAttribute("aria-selected", "true");
    input.setAttribute("aria-activedescendant", row.id);
    if (i !== 0) row.scrollIntoView({ block: "nearest" });
    else results.scrollTop = 0;
}

function highlight(parent, text, pattern) {
    // Build text nodes even when the query or a title contains markup.
    if (!pattern) return parent.append(text);
    text.split(pattern).forEach((part, i) => {
        if (i % 2 === 0) parent.append(part);
        else {
            const mark = document.createElement("mark");
            mark.textContent = part;
            parent.append(mark);
        }
    });
}

function render() {
    if (!index) return;
    const query = input.value.trim();
    if (query) {
        hits = search(index, query);
        status.textContent = hits.length ? hits.length + (hits.length === 1 ? " result" : " results") :
            "No results. Try a shorter name or an abbreviation.";
    } else {
        hits = recentPaths().map(path => index.find(item => item.entry.path === path)).filter(Boolean);
        status.textContent = hits.length ? "Recently viewed" : "Try a name, path or method";
        if (!hits.length) {
            hits = ["segtree", "BIT", "DSU", "Dijkstra", "HLD"].map(name => search(index, name)[0]).filter(Boolean);
        }
    }
    const terms = normalize(query).split(" ").filter(Boolean).sort((a, b) => b.length - a.length);
    pattern = terms.length ? new RegExp("(" + terms.join("|") + ")", "ig") : null;
    results.replaceChildren();
    selected = -1;
    input.removeAttribute("aria-activedescendant");
    if (hits.length) select(0);
}

// A single letter can match almost the entire library. Only create more
// highlighted rows when the user scrolls or navigates past the first batch.
function appendRows(end) {
    const fragment = document.createDocumentFragment();
    for (let i = results.childElementCount; i < Math.min(end, hits.length); ++i) {
        const { entry, reason } = hits[i];
        const row = document.createElement("a");
        row.href = dialog.dataset.root + entry.path;
        row.id = "library-hit-" + i;
        row.setAttribute("role", "option");
        row.setAttribute("aria-selected", "false");
        row.tabIndex = -1;
        const title = document.createElement("strong");
        const path = document.createElement("small");
        highlight(title, entry.title, pattern);
        const split = entry.path.lastIndexOf("/") + 1;
        highlight(path, entry.path.slice(0, split), pattern);
        path.append(document.createElement("wbr"));
        highlight(path, entry.path.slice(split), pattern);
        row.append(title, path);
        if (pattern && reason && !["Title", "File", "Path"].includes(reason.kind)) {
            const detail = document.createElement("small");
            detail.className = "search-match";
            detail.append(reason.kind + " · ");
            highlight(detail, reason.text, pattern);
            row.append(detail);
        }
        fragment.append(row);
    }
    results.append(fragment);
}

results.addEventListener("scroll", () => {
    if (results.childElementCount < hits.length &&
        results.scrollHeight - results.scrollTop - results.clientHeight < 200) {
        appendRows(results.childElementCount + batchSize);
    }
});

function openSearch() {
    if (!dialog.open) {
        previousFocus = document.activeElement;
        input.value = "";
        dialog.showModal();
        load();
        render();
    }
    input.focus();
}

launcher.hidden = false;
launcher.addEventListener("click", openSearch);
dialog.querySelector("button").addEventListener("click", () => dialog.close());
dialog.addEventListener("close", () => previousFocus?.focus({ preventScroll: true }));
dialog.addEventListener("click", event => {
    if (event.target === dialog) dialog.close();
});
input.addEventListener("input", render);
input.addEventListener("keydown", event => {
    if (event.isComposing || event.keyCode === 229 || selected === -1) return;
    if (event.key === "ArrowUp" || event.key === "ArrowDown") {
        event.preventDefault();
        const n = hits.length;
        select((selected + (event.key === "ArrowUp" ? -1 : 1) + n) % n);
    } else if (event.key === "Enter") {
        event.preventDefault();
        const row = results.children[selected];
        if (event.ctrlKey || event.metaKey) window.open(row.href, "_blank", "noopener");
        else row.click();
    }
});
document.addEventListener("keydown", event => {
    if (event.isComposing || event.altKey || event.repeat || event.keyCode === 229) return;
    const shortcut = (event.ctrlKey || event.metaKey) && event.key.toLowerCase() === "k";
    if (!shortcut && (event.key !== "/" || event.metaKey || event.ctrlKey ||
        event.target.isContentEditable || event.target.matches("input, textarea, select"))) return;
    event.preventDefault();
    openSearch();
});
if (document.readyState === "complete") load();
else window.addEventListener("load", load, { once: true });
