
FROM gcr.io/oss-fuzz-base/base-builder

RUN apt-get update && apt-get install -y make

# Copy the conti_test source code
COPY . $SRC/conti_test

# Copy the fuzzer and build script
COPY fuzzer.c $SRC/conti_test/
COPY build.sh $SRC/

WORKDIR $SRC/conti_test
