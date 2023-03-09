FROM oraclelinux:8
WORKDIR /usr/src
#RUN cd /etc/yum.repos.d/ && sed -i 's/mirrorlist/#mirrorlist/g' /etc/yum.repos.d/CentOS-* && sed -i 's|#baseurl=http://mirror.centos.org|baseurl=http://vault.centos.org|g' /etc/yum.repos.d/CentOS-* && yum update -qy && yum install gcc-c++ make git -qy
RUN yum update -qy && yum install gcc-c++ make git -qy
COPY ./build.sh ./


