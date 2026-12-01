# --- Etapa 1: Build ---
FROM ubuntu:24.04 AS build

# Descargar los paquetes esenciales y cmake, ninja y ca-certificates, necesarias para 
# construir la aplicación
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       build-essential cmake ninja-build ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Se establece el directorio de trabajo
WORKDIR /src

# Se copia el código fuente al directorio de trabajo
COPY src ./src

# Copia el archivo CMakeLists.txt para saber la estructura del proyecto
#y sus dependencias
COPY CMakeLists.txt .

# Genera los archivos necesarios para construir el proyecto en build/, usa Ninja
# como generador, especifica RELEASE como el tipo de la build y deshabilita los tests
# para la construcción de la imagen final.
RUN cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF \
    && cmake --build build

# --- Etapa 2: Runtime ---
FROM ubuntu:24.04 AS runtime
WORKDIR /app

# es necesario curl para el healthcheck
RUN apt-get update \
    && apt-get install -y --no-install-recommends curl \
    && rm -rf /var/lib/apt/lists/*

# Se crea un usuario de sistema con identificador 1001
# Copia el binario generado en la etapa del build
# Se ejecuta la aplicación con el usuario de sistema, evitando que tenga permisos de superusuario (root)
RUN useradd --system --uid 1001 app
COPY --from=build /src/build/servicio-cpp-gt1 .
USER app

# Se "expone" el puerto 8080 y se lanza el comando HEALTHCHECK periódicamente
EXPOSE 8080
HEALTHCHECK --interval=15s --timeout=3s --start-period=10s --retries=5 \
  CMD curl -fs http://localhost:8080/health | grep -q UP || exit 1

# Se arranca la aplicación
ENTRYPOINT ["./servicio-cpp-gt1"]