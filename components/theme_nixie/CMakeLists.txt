
set(GENERATE_SCRIPT ${CMAKE_SOURCE_DIR}/tools/img_converter/img_converter.py)
set(GENERATE_HEADER ${CMAKE_SOURCE_DIR}/tools/img_converter/header.hpp.tmpl)

set(INPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
set(OUTPUT_PATH "${CMAKE_CURRENT_BINARY_DIR}/nixie")

set(IMG_LIST 
    "0"
    "1"
    "2"
    "3"
    "4"
    "5"
    "6"
    "7"
    "8"
    "9"
    "dot_bg"
    "dot_on"
)

idf_component_register(
    INCLUDE_DIRS ${CMAKE_CURRENT_BINARY_DIR}
)

foreach(img ${IMG_LIST})
    # Print the image name to CMake output
    
    set(img_name "img_${img}")
    add_custom_command(
        OUTPUT ${OUTPUT_PATH}/${img_name}.hpp
        COMMAND ${CMAKE_COMMAND} -E echo "Generating for ${img_name}"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_PATH}
        COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} pipenv run env python ${GENERATE_SCRIPT} --class_name "Nixie${img}" --input ${INPUT_PATH}/${img}.png --output ${OUTPUT_PATH}/${img_name}.hpp
        DEPENDS ${GENERATE_SCRIPT} ${GENERATE_HEADER} ${INPUT_PATH}/${img}.png
        COMMENT "Running img_converter.py for ${img} using pipenv"
    )
    list(APPEND GENERATED_OUTPUTS ${OUTPUT_PATH}/${img_name}.hpp)
endforeach()

add_custom_target(generate_images_nixie ALL DEPENDS ${GENERATED_OUTPUTS})
add_dependencies(${COMPONENT_LIB} generate_images_nixie)
