# The Face Scan processor, always running on Railway (operator, 15/12/2026:
# "tem que ficar processando direto"). tools/deploy_processor.sh assembles the
# build context: the head mesh, the EOS model and the synthetic photos are not
# in git.
FROM rust:1.95-slim AS rust

FROM python:3.12-slim AS wheel
RUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev
COPY --from=rust /usr/local/rustup /usr/local/rustup
COPY --from=rust /usr/local/cargo /usr/local/cargo
ENV RUSTUP_HOME=/usr/local/rustup CARGO_HOME=/usr/local/cargo PATH=/usr/local/cargo/bin:$PATH
COPY processor/requirements.txt /build/
RUN pip install --no-cache-dir "$(grep '^maturin' /build/requirements.txt)"
COPY native/openmat_face /build/openmat_face
RUN cd /build/openmat_face && maturin build --release --locked --out /wheels

FROM python:3.12-slim
# What MediaPipe and OpenCV link to and the slim image lacks.
RUN apt-get update \
    && apt-get install -y --no-install-recommends libgl1 libegl1 libgles2 libglib2.0-0 libsm6 libice6 libxext6 libx11-6 \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app/processor
COPY processor/requirements.txt ./
COPY --from=wheel /wheels /wheels
RUN grep -v '^maturin' requirements.txt > /tmp/run.txt && pip install --no-cache-dir -r /tmp/run.txt /wheels/*.whl
COPY web /app/web
COPY skin.png /app/skin.png
COPY processor ./
ENV TEXTURE_BACKEND=rust PYTHONUNBUFFERED=1 PYTHONDONTWRITEBYTECODE=1 MPLCONFIGDIR=/tmp
# A whole scan of synthetic photos: an image that cannot do it is never deployed.
COPY sample /app/sample
RUN python pipeline.py models/mesh /app/sample /app/skin.png /tmp/out && test -s /tmp/out/face.json && rm -rf /tmp/out
USER 65532:65532
CMD ["python", "worker.py", "models/mesh", "/app/skin.png", "/app/sample"]
