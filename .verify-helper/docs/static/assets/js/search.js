import { normalize, prepareIndex, search } from "./search-engine.js";

const dialog = document.querySelector("#library-search");
const launcher = document.querySelector("#library-search-open");
const input = dialog.querySelector("input");
const results = dialog.querySelector("#search-results");
const status = dialog.querySelector(".search-status");
const manualCopy = dialog.querySelector(".search-manual-copy");
const historyKey = "m1une.recent";
let index, loading, previousFocus;
let selected = -1;
let hits = [];
let pattern;
let copyTimer;
let resultStatus;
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
    clearTimeout(copyTimer);
    manualCopy.hidden = true;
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
    resultStatus = status.textContent;
    const terms = normalize(query).split(" ").filter(Boolean).sort((a, b) => b.length - a.length);
    pattern = terms.length ? new RegExp("(" + terms.join("|") + ")", "ig") : null;
    results.replaceChildren();
    selected = -1;
    input.removeAttribute("aria-activedescendant");
    if (hits.length) select(0);
}

async function copyInclude(i) {
    const row = results.children[i];
    const directive = '#include "' + hits[i].entry.path + '"';
    clearTimeout(copyTimer);
    manualCopy.hidden = true;
    input.focus({ preventScroll: true });
    try {
        await navigator.clipboard.writeText(directive);
    } catch {
        if (!dialog.open || !row.isConnected || selected !== i) return;
        status.textContent = "Copy the selected line manually";
        manualCopy.value = directive;
        manualCopy.hidden = false;
        manualCopy.focus();
        manualCopy.select();
        return;
    }
    if (!dialog.open || !row.isConnected || selected !== i) return;
    status.textContent = "Copied " + directive;
    copyTimer = setTimeout(() => { status.textContent = resultStatus; }, 1600);
}

// A single letter can match almost the entire library. Only create more
// highlighted rows when the user scrolls or navigates past the first batch.
function appendRows(end) {
    const fragment = document.createDocumentFragment();
    for (let i = results.childElementCount; i < Math.min(end, hits.length); ++i) {
        const { entry, reason } = hits[i];
        const row = document.createElement("div");
        row.id = "library-hit-" + i;
        row.setAttribute("role", "row");
        row.setAttribute("aria-selected", "false");
        const page = document.createElement("div");
        page.setAttribute("role", "gridcell");
        const link = document.createElement("a");
        link.href = dialog.dataset.root + entry.path;
        link.tabIndex = -1;
        const title = document.createElement("strong");
        const path = document.createElement("small");
        highlight(title, entry.title, pattern);
        const split = entry.path.lastIndexOf("/") + 1;
        highlight(path, entry.path.slice(0, split), pattern);
        path.append(document.createElement("wbr"));
        highlight(path, entry.path.slice(split), pattern);
        link.append(title, path);
        if (pattern && reason && !["Title", "File", "Path"].includes(reason.kind)) {
            const detail = document.createElement("small");
            detail.className = "search-match";
            detail.append(reason.kind + " · ");
            highlight(detail, reason.text, pattern);
            link.append(detail);
        }
        page.append(link);
        const action = document.createElement("div");
        action.setAttribute("role", "gridcell");
        const button = document.createElement("button");
        button.type = "button";
        button.tabIndex = -1;
        button.textContent = "Copy";
        button.title = 'Copy #include "' + entry.path + '"';
        button.setAttribute("aria-label", button.title);
        button.addEventListener("click", () => {
            select(i);
            copyInclude(i);
        });
        action.append(button);
        row.append(page, action);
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
dialog.querySelector(".search-bar button").addEventListener("click", () => dialog.close());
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
        const link = results.children[selected].querySelector("a");
        if (event.ctrlKey || event.metaKey) window.open(link.href, "_blank", "noopener");
        else if (event.shiftKey) copyInclude(selected);
        else link.click();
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
