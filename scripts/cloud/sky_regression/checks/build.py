"""Build-level checks: the vanilla ROM, the boot smoke test and the event editor's tests."""

import hashlib
import os
import shutil
import subprocess
import sys
import tempfile

from harness import check, expect, fail, tree_stamp


def make(root, log, *args):
    with open(log, "w") as fh:
        rc = subprocess.run(["make", f"-j{os.cpu_count() or 4}", *args], cwd=root,
                            stdout=fh, stderr=subprocess.STDOUT).returncode
    if rc:
        tail = open(log).read().splitlines()[-15:]
        fail(f"make {' '.join(args)} failed (log {log}):\n      " + "\n      ".join(tail))


def git(root, *args):
    p = subprocess.run(["git", *args], cwd=root, capture_output=True, text=True)
    if p.returncode:
        fail(f"git {' '.join(args)}: {p.stderr.strip()}")
    return p.stdout.strip()


def rom_sha1(root):
    with open(os.path.join(root, "pmd_red.gba"), "rb") as fh:
        return hashlib.sha1(fh.read()).hexdigest()


def base_vanilla_sha1(root, logs, base):
    """sha1 of STORY=vanilla built from commit `base` with this toolchain. A
    clean build in a temporary worktree (a few minutes), cached per commit and
    compiler."""
    cc = subprocess.run(["arm-none-eabi-gcc", "--version"], capture_output=True, text=True).stdout
    key = f"{base}-{hashlib.sha1(cc.encode()).hexdigest()[:8]}"
    cache = os.path.join(root, "build", "vanilla_base", key)
    if os.path.exists(cache):
        with open(cache) as fh:
            return fh.read().strip()
    tmp = tempfile.mkdtemp(prefix="vanilla_base_")
    tree = os.path.join(tmp, "tree")
    try:
        git(root, "worktree", "add", "-q", "--detach", tree, base)
        shutil.copy(os.path.join(root, "baserom.gba"), tree)
        make(tree, os.path.join(logs, "make_vanilla_base.log"), "STORY=vanilla")
        sha = rom_sha1(tree)
    finally:
        subprocess.run(["git", "worktree", "remove", "--force", tree], cwd=root, capture_output=True)
        shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(os.path.dirname(cache), exist_ok=True)
    with open(cache, "w") as fh:
        fh.write(sha + "\n")
    return sha


@check("vanilla", "STORY=vanilla builds the same ROM as on master (VANILLA_BASE to pick another commit), "
       "then the sky build is restored", stage="first")
def vanilla_sha1(t):
    root, logs = t.env["root"], t.env["logs"]
    # where this branch left master: what its changes are measured against
    base = git(root, "merge-base", "HEAD", os.environ.get("VANILLA_BASE", "origin/master"))
    # Cache this tree's vanilla ROM by content hash: an unchanged tree skips
    # the vanilla build (and the sky restore after it) entirely. The base
    # ROM is cached separately, per base commit + compiler, above.
    roms = os.path.join(t.env["out"], "roms")
    stamp = tree_stamp(root, "STORY=vanilla+" + base)
    stamp_path = os.path.join(roms, "vanilla.stamp")
    cached = os.path.join(roms, "vanilla.gba")
    if os.path.exists(cached) and os.path.exists(stamp_path) \
            and open(stamp_path).read().strip() == stamp:
        sha = hashlib.sha1(open(cached, "rb").read()).hexdigest()
        want = base_vanilla_sha1(root, logs, base)
        expect(sha == want, f"STORY=vanilla sha1 {sha}, but {base[:9]} builds {want}: this change alters "
                            "Red's story build (fine only if that is meant)")
        return f"STORY=vanilla sha1 {sha} (cached, tree unchanged), as {base[:9]}"
    for p in ("pmd_red.elf", "pmd_red.gba"):
        if os.path.exists(os.path.join(root, p)):
            os.remove(os.path.join(root, p))
    make(root, os.path.join(logs, "make_vanilla.log"), "STORY=vanilla")
    sha = rom_sha1(root)
    # Cache the vanilla ROM before restoring the sky build over it.
    os.makedirs(roms, exist_ok=True)
    shutil.copy(os.path.join(root, "pmd_red.gba"), cached)
    with open(stamp_path, "w") as fh:
        fh.write(stamp + "\n")
    make(root, os.path.join(logs, "make_sky_restore.log"))
    want = base_vanilla_sha1(root, logs, base)
    expect(sha == want, f"STORY=vanilla sha1 {sha}, but {base[:9]} builds {want}: this change alters "
                        "Red's story build (fine only if that is meant)")
    return f"STORY=vanilla sha1 {sha}, as {base[:9]}"


@check("sky", "The sky ROM boots to the title menu (scripts/cloud/smoke_test.sh)")
def smoke_boot(t):
    root = t.env["root"]
    out = os.path.join(t.env.get("shots", t.env["out"]), "smoke")
    p = subprocess.run(["scripts/cloud/smoke_test.sh", "--rom", t.env["roms"]["sky"], "--out", out],
                       cwd=root, capture_output=True, text=True)
    fails = [ln for ln in p.stdout.splitlines() if ln.startswith("FAIL")]
    expect(p.returncode == 0, "; ".join(fails) or p.stdout[-500:] + p.stderr[-500:])
    return "SMOKE TEST PASSED"


@check("sky", "Every packed ground script reads back as the compiler made it (tools/check_script_pack.py)")
def script_pack_matches(t):
    # the tree's own build: "sky" is built last, so it is the one in place
    p = subprocess.run([sys.executable, "tools/check_script_pack.py"], cwd=t.env["root"],
                       capture_output=True, text=True)
    expect(p.returncode == 0, (p.stderr or p.stdout)[-600:])
    return p.stdout.strip()


@check("tools", "The event editor's formats round-trip and compile as shipped (tools/event_editor/test_event_editor.py)")
def event_editor_tests(t):
    p = subprocess.run([sys.executable, "-m", "unittest", "tools/event_editor/test_event_editor.py"],
                       cwd=t.env["root"], capture_output=True, text=True)
    last = (p.stderr.strip().splitlines() or ["?"])
    expect(p.returncode == 0, "\n      ".join(p.stderr.strip().splitlines()[-25:]))
    ran = next((ln for ln in last if ln.startswith("Ran ")), "")
    return f"{ran}: OK"
