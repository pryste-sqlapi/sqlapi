FROM redhat/ubi8
WORKDIR /usr/src
RUN cd && yum update -qy && yum install gcc-c++ make git -qy
COPY ./build.sh ./


