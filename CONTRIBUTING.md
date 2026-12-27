# Contributing to CheatRunner

Thanks for helping out. These rules are **mandatory** for every contribution, whether it is written by a person, by an AI/LLM agent, or by a person using one. A pull request that breaks them will be sent back or closed.

## The short version

1. **Test on a real PS5 before you open a pull request.** No exceptions for code.
2. **Understand the code before you change it.** No guessing.
3. **Make the smallest change that solves the problem.** One topic per pull request.
4. **No AI slop.** You must be able to explain every line you submit.
5. **Comments are rare and short.** Two lines at most.
6. **Update `CHANGELOG.md`** and sign your entry with your GitHub handle.
7. **Never claim something works if you did not verify it.**

---

## 1. Before you start

- For a new feature or a large change, **open an issue first** so we can agree on it before you spend time.
- Read the code you are about to change, its callers and the data it passes around.
- If a request can be read two ways, ask. Do not pick one silently.
- If there is a simpler way than the one requested, say so.

## 2. Setup and build

You need a Linux machine (or WSL), `make`, `python3`, the latest PS5 Payload SDK and a jailbroken PS5. Node.js is used to check the dashboard JavaScript when it is installed.

This repository does **not** include every file needed to build: the dashboard generators and the tile package are left out on purpose. Ask on [Discord](https://discord.gg/E4g6fEqp46) before starting on a code change.

```sh
export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
./build-cheatrunner.sh --clean   # -> build-make/CheatRunner.elf
```

Send the ELF to your PS5 with your ELF loader and open `http://<ps5-ip>:9999`.

| Folder | What is in it |
|---|---|
| `src/` | C and C++ backend that runs on the console |
| `src/web/` | Dashboard in plain HTML, CSS and JavaScript |
| `src/payload/` | Code injected into SceShellUI |
| `src/third_party/` | Bundled libraries |
| `tools/` | Build scripts |

The `src/dashboard_*.inc` files are generated from `src/web/`. Never edit them by hand.

## 3. Testing on the PS5

**Do not open a pull request with untested code.** A successful build proves that it compiles, not that it works. A browser on your computer is not the PS5 browser.

Before you submit:

- [ ] `./build-cheatrunner.sh --clean` adds **no compiler warnings** and reports no missing translations.
- [ ] You sent that exact ELF to a PS5 and used the feature you changed.
- [ ] You tried the failure cases: missing or broken cheat file, wrong game version, game closed or restarted, rest mode, no network.
- [ ] You checked the features next to yours that share the same code.
- [ ] For cheat, patch or hook changes: tried on a PS5 game **and** a PS4 game.
- [ ] For interface changes: checked on the **PS5 browser**, a phone-width screen (320 px) and a desktop.

Write the **firmware version** and what you tested in the pull request. If you could not test something, say which part and why.

No PS5? Open an issue with your idea or analysis instead of a pull request. Changes to documentation alone do not need a console.

## 4. Scope

- Touch only what the task needs. Do not reformat, rename or reorganize unrelated code.
- No features nobody asked for, no "just in case" options, no abstractions used once.
- No new dependency unless it is clearly needed. Explain why in the pull request.
- Do not change HTTP routes, JSON or INI formats, or file paths on the console without a reason and a way for existing users to keep their data.
- Found another bug along the way? Open a separate issue.

## 5. Code style

Match the file you are editing. When in doubt, copy the style of its neighbours, not your own habit.

**C and C++ (backend)**
- 2-space indent. Files and public functions use the `cr_` prefix, names are `snake_case`, globals start with `g_`, constants and macros are `UPPER_CASE`.
- Check the result of system calls and handle real errors where they happen.
- Log through `cr_log` with a level and a tag.

**JavaScript (dashboard)**
- Plain style: `var`, functions (`async`/`await` where needed), semicolons, single quotes. No framework, no build step, no new libraries.
- The PS5 browser is old and slow. Do not assume a new browser feature works there.
- Escape anything that comes from a file, a game or the network before putting it in HTML.

## 6. Comments

A comment exists to explain **why**, not to repeat **what** the code does.

- Add one only for a platform quirk, a workaround, a non-obvious assumption or a risky step.
- One line is best. **Two lines at most.**
- Plain and calm, like a note to the next developer. No stories, jokes, hype or all caps.
- No history ("previously we did…"), no test reports ("verified on 11.40"), no names of other projects.
- No `TODO` without a concrete reason.

```c
/* Good: says why. */
/* Older firmwares can still be loading Mono when the payload starts, so wait for it. */

/* Bad: repeats the code. */
/* Open the file and read it. */

/* Bad: a story. */
/* After a lot of debugging we found that sometimes the console might... */
```

If removing the comment loses nothing, remove it.

## 7. No AI slop

AI tools are welcome. Unreviewed output is not. You are responsible for every line, whoever typed it.

These get a pull request rejected:

- Invented PS5 functions, constants, offsets or `sce*` symbols.
- Code you cannot explain when a reviewer asks.
- Fallbacks for situations that cannot happen, and `try` blocks that swallow errors.
- Arbitrary sleeps and retries used to hide a bug.
- Fake progress, fake status or fake success.
- Wrapper functions, helpers and "managers" that add nothing.
- Comments on every line, or long essays above functions.
- Large rewrites or reformatting mixed into a fix.
- Unrelated files, debug code, notes or agent plans left in the diff.
- Weakening a check or a test so that something passes.
- Pull request descriptions full of filler or claims that were never checked.

## 8. PS5 safety

CheatRunner writes into the memory of running games and of the system UI. A mistake can crash the game, corrupt a save or hang the console.

- **Know your target.** Do not mix up PS4 and PS5, firmware versions or SDKs. Also, Orbis is PS4 and Prospero is PS5.
- **Verify before using** a symbol, struct layout, offset or authid, against the SDK or code that already works.
- **Never write to an address you have not validated.** If it cannot be resolved, refuse and say why.
- **Keep the safeguards:** version matching, conflict detection and restoring the original bytes.
- **Do not restart or kill the system UI.**
- **Keep user files.** Never overwrite or delete someone's cheats or patches without them asking.
- **Keep the existing path checks** on downloads and archives.

## 9. Interface

Make CheatRunner look more like itself, not like a different app.

- Never use `alert()`, `confirm()` or `prompt()`. Use the app's dialogs.
- One obvious primary action per screen. Dangerous actions are separated and say exactly what will be affected and whether it can be undone.
- Every screen needs its loading, empty and error states. Use skeletons or progress, not "Loading…". Errors should offer a way forward.
- Never overwrite silently. Offer replace, skip, keep both or cancel.
- Menus and dialogs must stay inside the screen. Touch and controller targets need to be large (about 44 px).
- Essential actions cannot depend on hover. Keep visible focus, and never show state by colour alone.
- Respect the Reduced visual effects preset, which the PS5 browser uses by default.
- Animation should explain a change. Respect `prefers-reduced-motion`, and do not replay entrance animations when data is polled.
- Do not use `transition-all`. Name the properties.

## 10. The PS5 browser

The PS5's WebKit is old and slow: no JIT, no OpenGL. Something that is smooth on your computer can stutter or lock up on the console. **CheatRunner treats it as its own target**, and every dashboard change must respect that.

### Telling it apart

`src/web/app.js` detects the console once. Use what is there and do not write your own user agent checks.

| Use | For |
|---|---|
| `isPS5` | Behaviour in JavaScript: less work, smaller chunks, slower polling |
| `.ps5` | CSS that only the console needs |
| `.lite` | Reduced visual effects: the default on PS5, but anyone can switch it |

Put a console limit behind `isPS5` or `.ps5`, and a decorative cost behind `.lite`. Keep the desktop and phone experience unchanged.

### Keep it light

- Render long lists in chunks, smaller on PS5 (see `GRID_CHUNK`, `PATCH_CHUNK` and `MOD_CHUNK`).
- Debounce search and filtering, with a longer delay on PS5.
- Poll less often on PS5, and never overlap requests.
- Avoid blur, shadows, filters and looping or large animations. Every new effect needs an off switch under `.lite`.
- No heavy libraries.

### What to watch for

- Flex `gap` does not work there. Use margins, or `grid-gap` in grids.
- Do not rely on newer CSS or JavaScript without trying it on the console.
- You steer a pointer with the D-pad. Keep the `.ps5 :focus` style visible and do not rely on keyboard shortcuts.

## 11. Translations

The **English text is the key**. CheatRunner ships English and 15 translations.

- Every new user-facing string goes into `src/web/locales/keys.json` and into **all 15** language files in `src/web/locales/`.
- Changing an English string means changing its key in all of those files.
- Paths, IDs, URLs, versions and logs stay left-to-right in Arabic and Persian.
- The build prints `i18n: <language> is missing ...` when a translation is missing. There must be none.

## 12. CHANGELOG.md

Every change a user can notice gets an entry, under the **current version at the top**, in `### Added`, `### Changed` or `### Fixed`. End it with your GitHub handle.

```markdown
### Added
- **Trainer:** cheats can be sorted by name. by @example

### Fixed
- **Patches:** a patch file with spaces in its name is now found. by @example
```

- Start with the page or feature in bold, then say what changed **for the user**, in plain English.
- No internal function names, no test results, no stories.
- Do not edit older versions inside `<details>`.
- **Do not bump the version.** The maintainer does that at release time.

## 13. Pull requests

- Branch from `main`. Keep it small and about one thing.
- Commit messages say what changed: `Fix patch lookup for names with spaces`.
- If you regenerate the `src/dashboard_*.inc` files, commit them with the `src/web/` change that produced them.
- Never commit `build-make/`, `dist/`, ELF or PKG files, logs, test binaries, tokens, passwords or personal data (account IDs, IP addresses, save files, game dumps).
- Add screenshots for interface changes.

The description is pre-filled from the [pull request template](.github/pull_request_template.md). Fill in every section, above all **Tested**. A pull request with an empty Tested section will not be reviewed.

## 14. Extra rules for AI/LLM agents

If you are an agent working in this repository, everything above applies to you, plus:

1. Follow these rules without being asked or reminded.
2. Read the relevant files before editing. Do not work from a filename or memory.
3. Keep facts from the repository separate from your assumptions.
4. **Never claim hardware testing.** Only the person with the console can do that. Say "not tested on a PS5".
5. Report each check as **passed**, **failed** or **not run**, with the reason.
6. Stop when the task is done. Do not polish or refactor what you were not asked to.
7. Do not commit, push, open pull requests or run anything destructive on a console unless the user asked for it.

## Reporting bugs

Open a [GitHub issue](https://github.com/notmaj0r/CheatRunner/issues/new/choose) and pick a template. Bug reports **require your firmware version and logs**: use the **Copy Logs** button, or take the log file from `/data/cheatrunner/` on the console. Remove personal data from logs first. You can also ask on [Discord](https://discord.gg/E4g6fEqp46).
