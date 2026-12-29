# Ankyo

A dark theme for VS Code that uses red and orange only for risky code.

![Screenshot](images/screenshot.png)

## Install

Download the `.vsix` from [Releases](https://github.com/banshutech/ankyo/releases), run "Install from VSIX...", then select the theme with `Ctrl+K` `Ctrl+T`. Rust highlighting requires rust-analyzer, and C and C++ highlighting requires Microsoft's C/C++ extension.

## Build

Requires [Bun](https://bun.sh/). Edit the colors in `build.js`, not the files in `themes/`, which are generated from it.

```sh
bun run build    # regenerate themes/
bun run package  # build, then create the .vsix
```

Run `git config core.hooksPath .githooks` once per clone to rebuild the theme and reinstall it in VS Code Insiders after every commit; open windows then offer to reload. Pushing a tag such as `v0.3.0`, matching the version in `package.json`, publishes the `.vsix` to Releases.

## License

[MIT](LICENSE), except the icon, which is adapted from [Irasutoya](https://www.irasutoya.com/).
