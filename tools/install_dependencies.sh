sudo apt update
sudo apt install -y \
  cmake \
  ninja-build \
  build-essential \
  libcurl4-openssl-dev \
  libjson-c-dev \
  libzip-dev \
  qt6-*-dev \
  zlib1g-dev

cd ../includes/third_party_includes
curl -sSL https://raw.githubusercontent.com/nothings/stb/master/stb_image.h -o stb_image.h

echo Setup finished