include(FetchContent)
FetchContent_Declare(waveshare_io
    URL https://codeload.github.com/hennejg/waveshare-ESP32-S3-io/tar.gz/bd78451de8fe874d4882add7db36a45a5d517e41
    URL_HASH SHA256=ba485045a7d744c86cb2d76c79d061a6a46782acf1d94fc7446a84e49c008fe8
    PATCH_COMMAND git apply --no-index --whitespace=nowarn "${EH_PROJECT_DIR}/esphub.patch")
FetchContent_GetProperties(waveshare_io)
if(NOT waveshare_io_POPULATED)
    FetchContent_Populate(waveshare_io)
endif()

FetchContent_Declare(waveshare_io_quickjs
    URL https://codeload.github.com/bellard/quickjs/tar.gz/04be246001599f5995fa2f2d8c91a0f198d3f34c
    URL_HASH SHA256=2a87ffcca6c870f764ce70a7736351bd7cff3dc1fb95a8fb059c260979f1e01a
    SOURCE_DIR "${waveshare_io_SOURCE_DIR}/components/quickjs/extern/quickjs")
FetchContent_GetProperties(waveshare_io_quickjs)
if(NOT waveshare_io_quickjs_POPULATED)
    FetchContent_Populate(waveshare_io_quickjs)
endif()

list(APPEND EXTRA_COMPONENT_DIRS "${waveshare_io_SOURCE_DIR}/components" "${EH_PROJECT_DIR}/full")
