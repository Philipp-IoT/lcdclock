set(IMG_CONVERTER_DIR ${CMAKE_CURRENT_LIST_DIR})

# Generate one header per image of a theme and make the calling component depend
# on them. Has to be called after idf_component_register().
#
# The images are read from the component directory. The headers are included as
# "<theme>/img_<image>.hpp" and define s<class_prefix><image>.
function(generate_theme_images theme class_prefix)
    set(images 0 1 2 3 4 5 6 7 8 9 dot_bg dot_on)
    set(script ${IMG_CONVERTER_DIR}/img_converter.py)
    set(template ${IMG_CONVERTER_DIR}/header.hpp.tmpl)
    set(output_dir ${CMAKE_CURRENT_BINARY_DIR}/${theme})

    foreach(image ${images})
        set(input ${CMAKE_CURRENT_SOURCE_DIR}/${image}.png)
        set(output ${output_dir}/img_${image}.hpp)
        add_custom_command(
            OUTPUT ${output}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${output_dir}
            COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} pipenv run env python ${script} --class_name "${class_prefix}${image}" --input ${input} --output ${output}
            DEPENDS ${script} ${template} ${input}
            COMMENT "Generating ${theme}/img_${image}.hpp"
        )
        list(APPEND outputs ${output})
    endforeach()

    add_custom_target(generate_images_${theme} ALL DEPENDS ${outputs})
    # Defined in the project's CMakeLists.txt
    add_dependencies(generate_images_${theme} prepare_image_converter)
    add_dependencies(${COMPONENT_LIB} generate_images_${theme})
endfunction()
