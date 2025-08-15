FROM mcr.microsoft.com/devcontainers/base:noble

RUN dpkg --add-architecture i386 && \
    apt-get update -qq && \
    apt-get install -qq -y \
    libncurses5-dev \
    libncursesw5-dev \
    curl \
    git \
    dirmngr \
    gnupg2 \
    gawk \
    unzip \
    rsync \
    build-essential \
    gcc-arm-none-eabi \
    gcc-arm-linux-gnueabi \
    u-boot-tools \
    libncurses5-dev \
    libc6:i386 \
    libstdc++6:i386 \
    zlib1g:i386 \
    pkg-config libxml2-dev uuid-dev libarchive-dev liblzo2-dev gcc-multilib automake autoconf fakeroot

# RUN useradd -ms /bin/bash user \
#     && usermod -aG sudo user \
#     && echo "user ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers \
#     && usermod -a -G root user

ADD arm-2009q1-203-arm-none-linux-gnueabi-i686-pc-linux-gnu.tar.bz2 /usr/share
COPY link-compiler.sh /home/root/link-compiler.sh
RUN bash /home/root/link-compiler.sh

# USER user
WORKDIR /root

ADD build_installguide_nx300.tar.gz .
RUN rsync -vuar ./build_installguide_nx300/ ./

RUN tar xvf scratchbox2.tar.gz
RUN ./config_scratchbox.sh

RUN tar xvf sbs.tar.gz
RUN tar xvf sbs-install.tar.gz

ENV PATH="$PATH:/root/sbs-install/bin"

USER root
