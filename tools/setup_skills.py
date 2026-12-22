import os
from pathlib import Path

from viking import ui

# TODO: possibly onboard this util to viking

def link_skills(link: Path, relative_target: Path) -> None:
    """Install skills by creating links from link to relative_target

    Both should be a `skills` directory containing one directory
    per skill. relative_target should be relative to the containing directory
    of the link

    This will fail loudly if the target already exists and is different from
    what would be installed, so existing skills with name collision will not
    be overwritten.
    """

    # the parent must exist for the relative target to be resolvable
    link.parent.mkdir(parents=True, exist_ok=True)
    target = link.parent / relative_target
    if target.is_symlink() or target.is_junction() or not target.is_dir():
        ui.bail("unexpected: link_skills: target must be a directory and not a symlink")

    # link the whole skills directory if possible
    if _try_link_directory(link, relative_target):
        return

    # link is a regular directory, link each skill individually.
    # the skill links are one level deeper, so go up one more level
    for skill_dir in sorted(target.iterdir()):
        if not skill_dir.is_dir():
            continue
        if not _try_link_directory(link / skill_dir.name, Path("..") / relative_target / skill_dir.name):
            ui.bail(f"cannot install skill: {link / skill_dir.name} already exists and is a directory")

def _try_link_directory(link: Path, relative_target: Path) -> bool:
    """Make link point to the target directory, without overwriting anything.
    relative_target is relative to the containing directory of the link.

    Returns False if the link is not safe to be created, when link is a regular directory.
    (Nothing is done).

    Bails if link exists but is something else that is not a link to target.
    """
    target = (link.parent / relative_target).resolve()
    # check for links first, since exists() and is_dir() follow links
    if link.is_symlink() or link.is_junction():
        if not link.exists():
            # broken link, safe to replace
            _remove_link(link)
        elif link.resolve() == target:
            return True
        else:
            ui.bail(f"{link} is a link to {link.resolve()}, expected {target}")
    elif link.is_dir():
        return False
    elif link.exists():
        ui.bail(f"{link} already exists and is not a directory")

    _create_link(link, relative_target)
    return True

def _remove_link(link: Path) -> None:
    """Remove a (possibly broken) symlink or junction, without touching its target. Inputs must be directories."""
    if os.name == "nt":
        # directory symlinks and junctions must be removed with rmdir on Windows
        try:
            os.rmdir(link)
            return
        except OSError:
            pass
    link.unlink()

def _create_link(link: Path, relative_target: Path) -> None:
    """Create a symlink at link pointing to relative_target (relative to the containing directory of link).
    Inputs must be directories. On Windows, falls back to a junction if symlinks
    are not permitted (requires admin or developer mode)."""
    try:
        link.symlink_to(relative_target, target_is_directory=True)
    except OSError as e:
        ERROR_PRIVILEGE_NOT_HELD = 1314
        if os.name != "nt" or getattr(e, "winerror", None) != ERROR_PRIVILEGE_NOT_HELD:
            raise
        ui.warn("failed to create symlink on Windows due to permission: falling back to junctions. Please enable Developer Mode")
        # junctions don't require any privilege, but they only support absolute targets
        import _winapi
        _winapi.CreateJunction(str((link.parent / relative_target).resolve()), str(link))
