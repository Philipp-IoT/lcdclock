# The following lines of boilerplate have to be in your project's CMakeLists
# in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(led_strip)

# Prepare Pipenv once instead of letting parallel image generators race to
# create and populate the same virtual environment.
set(IMAGE_CONVERTER_VENV_STAMP ${CMAKE_BINARY_DIR}/image_converter_venv.stamp)
add_custom_command(
    OUTPUT ${IMAGE_CONVERTER_VENV_STAMP}
    COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} pipenv install
    COMMAND ${CMAKE_COMMAND} -E touch ${IMAGE_CONVERTER_VENV_STAMP}
    DEPENDS ${CMAKE_SOURCE_DIR}/Pipfile
    COMMENT "Preparing the image converter Python environment"
)
add_custom_target(prepare_image_converter DEPENDS ${IMAGE_CONVERTER_VENV_STAMP})
add_dependencies(generate_images prepare_image_converter)
add_dependencies(generate_images_nixie prepare_image_converter)
