# This Dockerfile assumes that it is being built from the project root directory, e.g.:
# $ docker build -f docker/epiphyllum-room/Dockerfile -t epiphyllum-room .

# --- Builder ----------------
FROM opensauce04/azahar-build-environment:latest AS builder

RUN mkdir /var/epiphyllum-src/
COPY ./ /var/epiphyllum-src/

RUN mkdir ./builddir/
WORKDIR ./builddir/
RUN cmake /var/epiphyllum-src -G Ninja \
                          -DENABLE_QT=OFF \
                          -DENABLE_GDBSTUB=OFF \
                          -DENABLE_TESTS=OFF \
                          -DENABLE_ROOM=ON \
                          -DENABLE_ROOM_STANDALONE=ON
RUN ninja
RUN mv ./bin/Release/epiphyllum-room /usr/local/bin/

# --- Final ------------------
FROM debian:trixie AS final

RUN apt-get update && apt-get -y full-upgrade
RUN apt-get install -y iputils-ping net-tools

COPY --from=builder /usr/local/bin/epiphyllum-room /usr/local/bin/epiphyllum-room
