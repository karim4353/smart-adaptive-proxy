FROM ubuntu:22.04
RUN apt-get update && apt-get install -y build-essential python3 python3-pip
COPY src /opt/src
WORKDIR /opt/src
RUN make
EXPOSE 15000 9100
CMD ["/opt/src/proxy"]
