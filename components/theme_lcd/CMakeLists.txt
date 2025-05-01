idf_component_register()

set(GENERATE_FONT_SCRIPT ${CMAKE_SOURCE_DIR}/tools/img_converter/img_converter.py)

set(INPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
set(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR})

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
)

foreach(img ${IMG_LIST})
    # Print the image name to CMake output
    
    set(img_name "img_${img}")
    message(STATUS "Processing image: ${img} for ${OUTPUT_PATH}/${img_name}.hpp")
    add_custom_command(
        OUTPUT ${OUTPUT_PATH}/${img_name}.hpp
        COMMAND ${CMAKE_COMMAND} -E echo "Generating for ${img_name}"
        COMMAND ${CMAKE_COMMAND} -E env PYTHONPATH=$ENV{PYTHONPATH}
            ${CMAKE_COMMAND} -E env python ${GENERATE_FONT_SCRIPT} --input ${INPUT_PATH}/${img}.png --output ${OUTPUT_PATH}/${img_name}.hpp
        DEPENDS ${GENERATE_FONT_SCRIPT} ${INPUT_PATH}/${img}.png
        COMMENT "Running img_converter.py for ${img}"
    )
    list(APPEND GENERATED_OUTPUTS ${OUTPUT_PATH}/${img_name}.hpp)
endforeach()

add_custom_target(generate_images ALL DEPENDS ${GENERATED_OUTPUTS})
add_dependencies(${COMPONENT_LIB} generate_images)
