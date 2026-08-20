"""Fetch the Top-100-Liked plan and per-question data from the public LeetCode GraphQL API.

Usage:
    python tools/fetch.py plan            rebuild data/hot100.json, data/order.json, data/order.md
    python tools/fetch.py q <slug> ...    fetch raw question json into data/raw/<slug>.json
    python tools/fetch.py day <n>         fetch the 5 questions of day n and write statement_en.md
"""

import html
import json
import os
import re
import sys
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA = os.path.join(ROOT, "data")
RAW = os.path.join(DATA, "raw")
PROBLEMS = os.path.join(ROOT, "problems")
PER_DAY = 5
ENDPOINT = "https://leetcode.com/graphql/"
HEADERS = {"Content-Type": "application/json", "User-Agent": "Mozilla/5.0"}

PLAN_QUERY = """query q($slug: String!) {
  studyPlanV2Detail(planSlug: $slug) {
    name questionNum
    planSubGroups { slug name questionNum
      questions { titleSlug title questionFrontendId difficulty topicTags { slug } } }
  }
}"""

QUESTION_QUERY = """query q($t: String!) {
  question(titleSlug: $t) {
    questionFrontendId title titleSlug difficulty content hints
    exampleTestcases topicTags { slug }
    codeSnippets { lang code }
  }
}"""


def post(query, variables):
    body = json.dumps({"query": query, "variables": variables}).encode("utf-8")
    req = urllib.request.Request(ENDPOINT, data=body, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=30) as resp:
        payload = json.loads(resp.read().decode("utf-8"))
    if "errors" in payload:
        raise RuntimeError(payload["errors"])
    return payload["data"]


def write_text(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def build_plan():
    data = post(PLAN_QUERY, {"slug": "top-100-liked"})["studyPlanV2Detail"]
    write_text(os.path.join(DATA, "hot100.json"),
               json.dumps(data, ensure_ascii=False, indent=2))
    order = []
    for group in data["planSubGroups"]:
        for q in group["questions"]:
            k = len(order)
            day = k // PER_DAY + 1
            slot = k % PER_DAY + 1
            order.append({
                "index": k + 1,
                "day": day,
                "slot": slot,
                "id": q["questionFrontendId"],
                "slug": q["titleSlug"],
                "title": q["title"],
                "difficulty": q["difficulty"].capitalize(),
                "group": group["name"],
                "tags": [t["slug"] for t in q["topicTags"]],
                "dir": "day%02d-%d-%s-%s" % (day, slot,
                                             q["questionFrontendId"].zfill(4),
                                             q["titleSlug"]),
            })
    write_text(os.path.join(DATA, "order.json"),
               json.dumps(order, ensure_ascii=False, indent=2))
    lines = ["# Top 100 Liked - official order", "",
             "| # | Day | Slot | ID | Title | Difficulty | Group |",
             "|---|-----|------|----|-------|------------|-------|"]
    for it in order:
        lines.append("| %d | %d | %d | %s | %s | %s | %s |" % (
            it["index"], it["day"], it["slot"], it["id"], it["title"],
            it["difficulty"], it["group"]))
    write_text(os.path.join(DATA, "order.md"), "\n".join(lines) + "\n")
    print("plan: %d questions, %d groups" % (len(order), len(data["planSubGroups"])))
    return order


def load_order():
    with open(os.path.join(DATA, "order.json"), encoding="utf-8") as f:
        return json.load(f)


def fetch_question(slug):
    q = post(QUESTION_QUERY, {"t": slug})["question"]
    write_text(os.path.join(RAW, slug + ".json"),
               json.dumps(q, ensure_ascii=False, indent=2))
    return q


BLOCK_OPEN = re.compile(r"<(p|div|li|ul|ol|br|h[1-6])\b[^>]*>", re.I)
BLOCK_CLOSE = re.compile(r"</(p|div|li|ul|ol|h[1-6])>", re.I)


def html_to_md(content):
    text = content.replace("\r\n", "\n")
    pres = []

    def stash(m):
        pres.append(m.group(1))
        return "\n@@PRE%d@@\n" % (len(pres) - 1)

    text = re.sub(r"<pre>(.*?)</pre>", stash, text, flags=re.S | re.I)
    text = re.sub(r"<sup>(.*?)</sup>", r"^\1", text, flags=re.S | re.I)
    text = re.sub(r"<sub>(.*?)</sub>", r"_\1", text, flags=re.S | re.I)
    text = re.sub(r"<code>(.*?)</code>", r"`\1`", text, flags=re.S | re.I)
    text = re.sub(r"<(strong|b)(\s[^>]*)?>|</(strong|b)>", "**", text, flags=re.I)
    text = re.sub(r"<(em|i)(\s[^>]*)?>|</(em|i)>", "*", text, flags=re.I)
    text = re.sub(r"<li[^>]*>", "\n- ", text, flags=re.I)
    text = re.sub(r"<img[^>]*>", "", text, flags=re.I)
    text = BLOCK_CLOSE.sub("\n", text)
    text = BLOCK_OPEN.sub("\n", text)
    text = re.sub(r"<[^>]+>", "", text)
    text = html.unescape(text)
    for i, block in enumerate(pres):
        block = re.sub(r"<[^>]+>", "", block)
        block = html.unescape(block).strip("\n")
        text = text.replace("@@PRE%d@@" % i, "```\n" + block + "\n```")
    text = re.sub(r"[ \t]+\n", "\n", text)
    text = re.sub(r"\n{3,}", "\n\n", text)
    text = re.sub(r"\*\*\s*\*\*", "", text)
    return text.strip() + "\n"


def cpp_snippet(q):
    for s in q["codeSnippets"]:
        if s["lang"] == "C++":
            return s["code"]
    return ""


def problem_dir(item):
    return os.path.join(PROBLEMS, item["dir"])


def write_statement(item, q):
    parts = ["# %s. %s" % (q["questionFrontendId"], q["title"]), "",
             "- Difficulty: %s" % item["difficulty"],
             "- Group: %s" % item["group"],
             "- Link: https://leetcode.com/problems/%s/" % q["titleSlug"],
             "- Tags: %s" % ", ".join(item["tags"]), "",
             "## Statement", "", html_to_md(q["content"])]
    if q["hints"]:
        parts.append("## Official hints")
        parts.append("")
        for i, h in enumerate(q["hints"], 1):
            parts.append("%d. %s" % (i, html_to_md(h).strip()))
        parts.append("")
    parts += ["## Example testcases (raw)", "", "```",
              q["exampleTestcases"], "```", "",
              "## LeetCode C++ signature", "", "```cpp", cpp_snippet(q), "```", ""]
    write_text(os.path.join(problem_dir(item), "statement_en.md"),
               "\n".join(parts))


def do_day(n):
    order = load_order()
    items = [it for it in order if it["day"] == n]
    for item in items:
        q = fetch_question(item["slug"])
        write_statement(item, q)
        print("day %d: #%s %s" % (n, item["id"], item["title"]))


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return
    cmd = sys.argv[1]
    if cmd == "plan":
        build_plan()
    elif cmd == "q":
        for slug in sys.argv[2:]:
            fetch_question(slug)
            print("fetched", slug)
    elif cmd == "day":
        do_day(int(sys.argv[2]))
    else:
        print(__doc__)


if __name__ == "__main__":
    main()
