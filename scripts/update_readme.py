import datetime
import json
import os
import pathlib
import re

OS_ORDER = ["Linux", "macOS", "Windows", "FreeBSD", "OpenBSD"]
STATUS_DIR = pathlib.Path("ci-statuses")
README_PATH = pathlib.Path("README.md")
START_MARKER = "<!-- CI-STATUS:START -->"
END_MARKER = "<!-- CI-STATUS:END -->"
RUN_URL = os.environ.get("RUN_URL", "")

# 1. Load uploaded JSON status files
results = {}
if STATUS_DIR.exists():
    for file in STATUS_DIR.glob("status-*.json"):
        data = json.loads(file.read_text(encoding="utf-8"))
        results[data["os"]] = data

def badge(state: str) -> str:
    if state == "pass":
        return "![Pass](https://img.shields.io/badge/pass-2ea44f?style=flat-square)"
    if state == "fail":
        return "![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square)"
    return "![Skipped](https://img.shields.io/badge/skipped-lightgrey?style=flat-square)"

def icon(state: str) -> str:
    return {"pass": "✅ Pass", "fail": "❌ Fail"}.get(state, "⏭️ Skipped")

# 2. Build Markdown tables
now_utc = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")

summary_lines = [
    "## Multi-OS C23 CI Results",
    "",
    "| OS | Compile | Smoke Test |",
    "|---|---|---|",
]

readme_lines = [
    "| OS | Compile | Smoke Test | Overall |",
    "|---|---|---|---|",
]

for os_name in OS_ORDER:
    entry = results.get(os_name, {"build": "fail", "smoke": "skipped"})
    b, s = entry["build"], entry["smoke"]
    overall = "pass" if (b == "pass" and s == "pass") else "fail"

    summary_lines.append(f"| **{os_name}** | {icon(b)} | {icon(s)} |")
    overall_link = f"[{badge(overall)}]({RUN_URL})" if RUN_URL else badge(overall)
    readme_lines.append(f"| **{os_name}** | {badge(b)} | {badge(s)} | {overall_link} |")

readme_lines.append("")
readme_lines.append(f"*Last updated: {now_utc} ([view run]({RUN_URL}))*")

# 3. Write GitHub Job Summary
summary_file = os.environ.get("GITHUB_STEP_SUMMARY")
if summary_file:
    with open(summary_file, "a", encoding="utf-8") as f:
        f.write("\n".join(summary_lines) + "\n")

# 4. Update README.md between markers
if README_PATH.exists():
    content = README_PATH.read_text(encoding="utf-8")
    pattern = re.compile(
        rf"{re.escape(START_MARKER)}.*?{re.escape(END_MARKER)}",
        re.DOTALL,
    )
    if pattern.search(content):
        replacement = f"{START_MARKER}\n" + "\n".join(readme_lines) + f"\n{END_MARKER}"
        README_PATH.write_text(pattern.sub(replacement, content, count=1), encoding="utf-8")
    else:
        print("Warning: CI-STATUS markers not found in README.md; skipping README edit.")
