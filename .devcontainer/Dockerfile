FROM mcr.microsoft.com/devcontainers/base:ubuntu

# Actualizar e instalar herramientas necesarias de forma limpia
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    g++ \
    make \
    git \
    && rm -rf /var/lib/apt/lists/*

# Establecer el directorio de trabajo por defecto
WORKDIR /workspace