# HTTP Server

Testing LazyVim setup....

## Neovim Setup

(note if using LazyVim lang.markdown do `:MarkdownPreview` to preview this .md)

This project makes use of a devcontainer using podman for reproducibility. To use Neovim within this devcontainer we recommend you use the `devcontainer/cli` tool found [here](https://github.com/devcontainers/cli?tab=readme-ov-file#try-it-out).

To start the devcontainer using podman do the following from the project root:

```bash
devcontainer up --docker-path podman --remove-existing-container --workspace-folder .
```

To do a full clean rebuild without docker cache use:

```bash
devcontainer up --docker-path podman --remove-existing-container --build-no-cache --workspace-folder .
```

Once the container is running start a bash terminal inside the running devcontainer:

```bash
devcontainer exec --docker-path podman --workspace-folder . bash
```

From there you can launch Neovim:

```bash
nvim . 
```
