---
name: open-pr
description: Open a pull request in this YAWWv1 repo, including the required version bump in `package.json` and a PR title that starts with that version. Use whenever the user asks to open, create, raise or submit a PR / pull request, or to "send this for review" or "PR this branch", even if they don't mention the version. Also use when pushing more work to a branch with an open PR, or when editing an open PR's title or description.
---

# open-pr

Every PR in this repo releases a new version. Merging to `master` builds the watchface and releases it, tagged with the `version` from `package.json` (`.github/workflows/release.yml`), and the PR checks fail if that tag already exists (`.github/workflows/build_checks.yml`). So the version has to be bumped before the PR is opened.

## 1. Check the state of the branch

```bash
git fetch origin --tags
git status --short
git log --oneline origin/master..HEAD
git diff origin/master...HEAD
gh pr list --head "$(git branch --show-current)" --state open --json number,title,url
```

- On `master`, create a new branch first.
- If there are uncommitted or untracked files, ask which of them belong in the PR, unless the user already said. They may be unrelated work in progress.
- If the branch already has an open PR, update it instead of creating another one.

## 2. Bump the version

ALWAYS bump the `version` in `package.json` before opening a PR. The `version` in `pyproject.toml` is an unused placeholder, leave it.

Compare the version on the branch with the one on `master`:

```bash
git show origin/master:package.json   # doesn't exist if `master` predates it
python3 scripts/get_project_version.py
git tag -l "$(python3 scripts/get_project_version.py)"
```

The branch is already bumped if its version is higher than the one on `master` and the last command prints nothing. In that case keep it, as one PR gets one bump. This is common when updating an open PR.

Otherwise, raise the version above the one on `master`, to a version that has no tag:

- **Patch** (`1.5.0` -> `1.5.1`): config, CI, docs and other changes that don't reach the watch.
- **Minor** (`1.5.1` -> `1.6.0`): anything that changes the watchface. The watch only sees `major.minor`, so a new store release needs at least this.

A version or bump level given by the user takes precedence. If you can't tell which level fits, ask. Then run, which updates `package.json` and `package-lock.json`:

```bash
npm version <version> --no-git-tag-version
```

Commit both files on the branch.

## 3. Run the checks

```bash
uv run poe check
uv run poe build
```

The PR workflow runs these too, but run them locally first to catch failures before pushing. If something fails, tell the user before going on.

## 4. Push and open the PR

The title MUST start with the version number from `package.json`, exactly as written there (no `v` prefix), followed by a colon and a short summary:

```
<version>: <summary>
```

For example: `1.6.0: fix the layout on emery`.

Write the description from the whole diff against `master`, not only the latest commit:

```markdown
## Summary
- <what changed, and why if it isn't obvious>

Bumps the version to <version>.
```

For a large PR, group the bullets under short bold headings. Only mention testing that was actually done. Keep any attribution lines you were told to end PR descriptions with.

```bash
git push -u origin HEAD
gh pr create --base master --title "<version>: <summary>" --body-file <file>
```

To update an open PR, push, then run `gh pr edit <number>` with `--title` and `--body-file` so that both match the current version and diff. Keep anything in the existing description that the user added.

Finish by giving the user the PR URL, its title, and the old and new versions.
