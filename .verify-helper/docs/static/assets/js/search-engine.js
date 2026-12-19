// Keep the index independent of the DOM so ranking can be tested in CI.
export function normalize(text) {
    return text.normalize("NFKC").replace(/\.hpp$/i, "")
        .replace(/([a-z0-9])([A-Z])/g, "$1 $2")
        .replace(/([A-Z])([A-Z][a-z])/g, "$1 $2")
        .toLowerCase().replace(/[^\p{L}\p{N}\p{M}]+/gu, " ").trim();
}

export function prepareIndex(entries) {
    return entries.flatMap(page => [page, ...(page.guides || [])]).map(entry => {
        const fields = [];
        const guide = entry.path.includes("#");
        function add(text, kind, weight) {
            const value = normalize(text);
            fields.push({ text, kind, weight, value, compact: value.replaceAll(" ", "") });
        }
        if (guide) {
            add(entry.title, "Title", 800);
            // Exact guide topics outrank generic method names, but not header aliases.
            for (const name of entry.aliases) add(name, "Alias", 900);
            return { entry, fields, guide };
        }
        add(entry.title, "Title", 1000);
        add(entry.path.split("/").pop(), "File", 1000);
        for (const name of entry.symbols) add(name, "API", 1000);
        for (const name of entry.aliases || []) add(name, "Alias", 950);
        for (const name of entry.methods) add(name, "Method", 850);
        add(entry.path, "Path", 650);
        add(entry.category, "Category", 500);
        return { entry, fields, guide };
    });
}

// One substitution, insertion, deletion or adjacent transposition.
function near(a, b) {
    if (Math.abs(a.length - b.length) > 1) return false;
    if (a.length > b.length) return near(b, a);
    let i = 0;
    while (i < a.length && a[i] === b[i]) ++i;
    if (a.length < b.length) return a.slice(i) === b.slice(i + 1);
    return a.slice(i + 1) === b.slice(i + 1) ||
        (a[i] === b[i + 1] && a[i + 1] === b[i] && a.slice(i + 2) === b.slice(i + 2));
}

function score(field, word) {
    if (field.compact === word) return field.weight;
    if (field.compact.startsWith(word)) return field.weight * 0.8;
    if (field.kind === "File" && field.value.endsWith(" " + word)) return field.weight * 0.82;
    if (field.value.includes(" " + word)) return field.weight * 0.7;
    // Short Latin abbreviations such as nCr should not match inside "increasing".
    if (/^[a-z0-9]{1,3}$/.test(word)) return 0;
    return field.compact.includes(word) ? field.weight * 0.4 : 0;
}

export function search(index, query) {
    // A Japanese suffix can be entered without a space, e.g. 最短経路ガイド.
    const text = query.normalize("NFKC").replace(/(?:ガイド|がいど)(?:一覧)?/g, " guide ");
    const guidesOnly = /\bguides?\b/i.test(text);
    const candidates = guidesOnly ? index.filter(item => item.guide) : index;
    // Preserve compound identifiers such as max_right as a single term.
    const words = text.replace(/\bguides?\b/ig, " ").split(/\s+/)
        .map(normalize).filter(Boolean).map(w => w.replaceAll(" ", ""));
    if (!words.length) return guidesOnly ? candidates : [];
    const compact = words.join("");
    const hits = [];
    entries: for (const { entry, fields, guide } of candidates) {
        let total = 0;
        let reason;
        for (const word of words) {
            let best = 0;
            let match;
            for (const field of fields) {
                const value = score(field, word);
                if (value > best) {
                    best = value;
                    match = field;
                }
            }
            if (!match) continue entries;
            if (!["Title", "File", "Path"].includes(match.kind)) reason = match;
            total += best;
        }
        let bonus = 0;
        for (const field of fields) {
            if (field.compact === compact && field.weight > bonus) {
                bonus = field.weight;
                reason = field;
            } else if (words.length > 1 && field.compact.includes(compact)) {
                // Prefer floor_kth_root over unrelated kth and root methods.
                bonus = Math.max(bonus, field.weight * 0.5);
            }
        }
        hits.push({ entry, guide, reason, score: total / words.length + bonus });
    }
    if (!hits.length && compact.length >= 4) {
        for (const { entry, fields, guide } of candidates) {
            const reason = fields.find(f => f.weight >= 850 && (
                near(compact, f.compact) || (f.kind === "Title" && f.value.split(" ").some(part => near(compact, part)))
            ));
            if (reason) hits.push({ entry, guide, reason, score: 100 });
        }
    }
    return hits.sort((a, b) => b.score - a.score ||
        a.entry.path.length - b.entry.path.length ||
        a.entry.title.length - b.entry.title.length || a.entry.path.localeCompare(b.entry.path));
}
