include(${CMAKE_CURRENT_LIST_DIR}/../../tools/img_converter/generate_images.cmake)

idf_component_register(
    INCLUDE_DIRS ${CMAKE_CURRENT_BINARY_DIR}
)

generate_theme_images(lcd LcdDigit)
