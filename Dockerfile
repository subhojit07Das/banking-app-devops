# ---------- Stage 1: builder ----------

FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y build-essential cmake ca-certificates

WORKDIR /app
COPY CMakeLists.txt .
COPY src/ src/
COPY tests/ tests/

WORKDIR /app/build
RUN cmake ..
RUN make

# ---------- Stage 2: final image ----------

FROM ubuntu:24.04

WORKDIR /app
COPY --from=builder /app/build/bank_app .

CMD ["./bank_app"]
