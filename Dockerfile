FROM ubuntu:24.04

RUN apt-get update && apt-get install -y build-essential cmake ca-certificates

WORKDIR /app
COPY CMakeLists.txt .
COPY src/ src/
COPY tests/ tests/

WORKDIR /app/build
RUN cmake ..
RUN make

CMD ["./bank_app"]