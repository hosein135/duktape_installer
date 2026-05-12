git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
sudo apt-get install curl zip unzip tar build-essential gcc g++ make
./bootstrap-vcpkg.sh
./vcpkg integrate install
./vcpkg install duktape