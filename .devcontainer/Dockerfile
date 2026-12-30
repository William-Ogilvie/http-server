FROM mcr.microsoft.com/devcontainers/base:debian13

RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
  && apt-get -y install --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    gdb \
    clangd \
    ripgrep \
    fd-find \
    curl \
    tar \
  && ln -s $(which fdfind) /usr/local/bin/fd \
  && apt-get clean -y && rm -rf /var/lib/apt/lists/*

# Install Neovim
RUN curl -LO https://github.com/neovim/neovim/releases/latest/download/nvim-linux-x86_64.tar.gz \
    && tar -C /opt -xzf nvim-linux-x86_64.tar.gz \
    && ln -s /opt/nvim-linux-x86_64/bin/nvim /usr/local/bin/nvim \
    && rm nvim-linux-x86_64.tar.gz

# Install tree-sitter CLI directly from official GitHub release
RUN curl -LO https://github.com/tree-sitter/tree-sitter/releases/latest/download/tree-sitter-linux-x64.gz \
    && gunzip tree-sitter-linux-x64.gz \
    && mv tree-sitter-linux-x64 /usr/local/bin/tree-sitter \
    && chmod +x /usr/local/bin/tree-sitter

# Pre-create cache and local dirs owned by vscode so volume mounts don't leave 
# parent dirs owned by root
RUN mkdir -p /home/vscode/.cache/nvim /home/vscode/.cache/tree-sitter \
  /home/vscode/.local/share/nvim /home/vscode/.local/state/nvim \
  && chown -R vscode:vscode /home/vscode/.cache /home/vscode/.local

