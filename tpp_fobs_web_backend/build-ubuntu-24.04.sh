docker build -f ubuntu-24.04.dockerfile -t build-ubuntu-24.04 . && \
docker run --rm -it \
  -v "$PWD/..:/work" \
  -w /work/tpp_fobs_web_backend \
  build-ubuntu-24.04