# Network-facing worker: rebrew-sr + wibo/CL.EXE from the pinned MSVC image.
# No Docker socket, no rebrew, no git. Build with worker-build.sh.
ARG MSVC_IMAGE=rebrew/msvc:6.0-sp5-pp-win32
FROM rust:1.95-slim-bookworm AS sr
WORKDIR /src
COPY rebrew-sr/ ./
RUN cargo build --release --offline && strip target/release/rebrew-sr

FROM ${MSVC_IMAGE}
USER root
RUN apt-get update \
 && apt-get install -y --no-install-recommends python3 \
 && rm -rf /var/lib/apt/lists/*
COPY --from=sr /src/target/release/rebrew-sr /usr/local/bin/rebrew-sr
COPY gateway/server.py /app/server.py
RUN useradd --system --uid 10001 --home /work worker \
 && mkdir -p /work /reports && chown worker /work /reports
USER worker
ENV PIPELINE_MODE=worker \
    PIPELINE_PROJECT=/snapshot \
    PIPELINE_ORIGINALS=/originals \
    PIPELINE_WORK_ROOT=/work \
    PIPELINE_REPORT_ROOT=/reports \
    PIPELINE_REBREW_SR=/usr/local/bin/rebrew-sr \
    PIPELINE_HOST=0.0.0.0 \
    PIPELINE_PORT=8765 \
    PIPELINE_PUBLIC_URL=http://rebrew-worker:8765 \
    HOME=/work
EXPOSE 8765
ENTRYPOINT ["python3", "/app/server.py"]
