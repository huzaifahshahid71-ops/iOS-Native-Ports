import os
import posixpath
import re

LINK = re.compile(r"(\]\()([^)\s]+)(\))")
FENCE = re.compile(r"^\s*(```|~~~)")
ITEM = re.compile(r"^( *)([-*+]|(\d+)[.)]) +")


def slugify(text, separator):
    text = text.strip().lower()
    return "".join(c for c in text if c.isalnum() or c in " -_").replace(" ", separator)


def on_config(config):
    config["mdx_configs"].setdefault("toc", {})["slugify"] = slugify
    return config


def github_link(match, page_dir, docs_prefix, repo_dir, files, blob, tree):
    target = match.group(2)
    if re.match(r"[a-z][a-z0-9+.-]*:", target) or target.startswith(("#", "/")):
        return match.group(0)
    path, hash_, fragment = target.partition("#")
    within_docs = posixpath.normpath(posixpath.join(page_dir, path))
    if not within_docs.startswith("../") and files.get_file_from_path(within_docs) is not None:
        return match.group(0)
    in_repo = posixpath.normpath(posixpath.join(docs_prefix, within_docs))
    base = tree if os.path.isdir(os.path.join(repo_dir, in_repo)) else blob
    return match.group(1) + base + in_repo + hash_ + fragment + match.group(3)


def on_page_markdown(markdown, page, config, files):
    blob = config["repo_url"].rstrip("/") + "/blob/main/"
    tree = config["repo_url"].rstrip("/") + "/tree/main/"
    repo_dir = os.path.dirname(os.path.abspath(config["config_file_path"]))
    page_dir = posixpath.dirname(page.file.src_uri)
    docs_prefix = posixpath.relpath(os.path.abspath(config["docs_dir"]), repo_dir).replace(os.sep, "/")
    out = []
    fenced = False
    for line in markdown.split("\n"):
        if FENCE.match(line):
            fenced = not fenced
        if fenced:
            out.append(line)
        else:
            out.append(LINK.sub(lambda match: github_link(match, page_dir, docs_prefix, repo_dir, files, blob, tree),
                                line))
    return "\n".join(github_lists(out))


def can_interrupt(match):
    return match.group(3) is None or match.group(3) == "1"


def github_lists(lines):
    out = []
    in_list = False
    content = 0
    fence = None
    loose = False
    for line in lines:
        indent = len(line) - len(line.lstrip(" "))
        shift = max(0, 4 - content) if in_list else 0
        if fence is not None:
            if FENCE.match(line):
                fence = None
            out.append(" " * shift + line if in_list and line.strip() else line)
            continue
        if not line.strip():
            loose = loose or in_list
            out.append(line)
            continue
        if FENCE.match(line):
            fence = indent
            if in_list and indent >= content:
                out.append(" " * shift + line)
            else:
                in_list = in_list and indent > 0
                out.append(line)
            continue
        item = ITEM.match(line)
        previous = out[-1] if out else ""
        if indent == 0 and item and (can_interrupt(item) or (in_list and previous.strip())):
            after_text = not in_list and not previous.startswith(("#", "|", ">"))
            if previous.strip() and (after_text or (in_list and loose)):
                out.append("")
            in_list, loose = True, False
            content = len(item.group(0))
            out.append(line)
            continue
        if in_list and indent >= content:
            lazy = item and not can_interrupt(item) and previous.strip()
            out.append(line if lazy else " " * shift + line)
            continue
        if indent == 0 and not previous.strip():
            in_list = loose = False
        out.append(line)
    return out
