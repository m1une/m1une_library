(() => {
    const source = document.getElementById("unbundled");
    const bundle = document.getElementById("bundled");
    const status = document.getElementById("bundle-status");

    async function copy(code, button) {
        try {
            if (navigator.clipboard) {
                await navigator.clipboard.writeText(code.textContent);
            } else {
                const selection = window.getSelection();
                selection.selectAllChildren(code);
                const copied = document.execCommand("copy");
                selection.removeAllRanges();
                if (!copied) throw new Error("Copy failed");
            }
            button.textContent = "Copied!";
        } catch {
            window.getSelection().selectAllChildren(code);
            button.textContent = "Selected";
        }
        setTimeout(() => { button.textContent = "Copy"; }, 1200);
    }

    function addButtons(code) {
        const pre = code.parentElement;
        const wrapper = document.createElement("div");
        wrapper.style.position = "relative";
        pre.replaceWith(wrapper);
        wrapper.append(pre);
        function addButton(label, className, action) {
            const button = document.createElement("button");
            button.type = "button";
            button.className = "code-btn " + className;
            button.textContent = label;
            button.addEventListener("click", () => action(button));
            wrapper.append(button);
        }
        addButton("Copy", "code-copy-btn", button => copy(code, button));
        if (source.dataset.bundle && source.contains(code)) addButton("Bundle", "code-bundle-btn", showBundle);
        if (bundle.contains(code)) addButton("Unbundle", "code-bundle-btn", () => {
            bundle.hidden = true;
            source.hidden = false;
            source.querySelector(".code-bundle-btn").focus({ preventScroll: true });
        });
    }

    async function showBundle(button) {
        if (!bundle.childElementCount) {
            button.disabled = true;
            button.textContent = "Loading…";
            status.textContent = "";
            try {
                const response = await fetch(source.dataset.bundle);
                if (!response.ok) throw new Error("Download failed");
                const doc = new DOMParser().parseFromString(await response.text(), "text/html");
                const code = doc.querySelector("figure.highlight > pre > code");
                if (!code) throw new Error("Missing code");
                bundle.append(code.closest("figure"));
                addButtons(code);
            } catch {
                status.textContent = "Could not load bundled code. Press Bundle to retry.";
                return;
            } finally {
                button.textContent = "Bundle";
                button.disabled = false;
            }
        }
        source.hidden = true;
        bundle.hidden = false;
        bundle.querySelector(".code-bundle-btn").focus({ preventScroll: true });
    }

    document.querySelectorAll("pre > code").forEach(addButtons);
})();
