cmake_minimum_required(VERSION 3.20)
project(engq LANGUAGES CXX C)

add_library(${PROJECT_NAME} STATIC 
    dum.cpp

    #augmatn.cpp
    #augmatz.cpp
    #augmatz2.cpp
    #d2_bwo.cpp
    #d2_bws.cpp
    #d2_dx9asmshaders.cpp
    #d2_dx9bo.cpp
    #d2_dx9effectshaders.cpp
    #d2_dx9_font.cpp
    d2_font.cpp
    #d2_fontq.cpp
    d2_keyf.cpp
    d2_light.cpp
    d2_model.cpp
    d2_software.cpp
    #d2_software_font.cpp
    #d2_sprite.cpp
    d2_texman.cpp
    d2_tree.cpp
    d2_vid3d.cpp
    #d2_viewport.cpp
    d_floattri.cpp
    #math_abstract.cpp
    #m_audio.cpp
    m_bitmap32.cpp
    m_bitmap8.cpp
    #m_chunk.cpp
    m_debp.cpp
    #m_device.cpp
    m_dir.cpp
    m_err.cpp
    m_file.cpp
    #m_floatconv.cpp
    m_gfx.cpp
    #m_gfx_dds.cpp
    m_gfx_jpg.cpp
    #m_gfx_lbm.cpp
    m_gfx_pcx.cpp
    m_gfx_png.cpp
    LodePNG/lodepng.cpp
    #m_gfx_tga.cpp
    #m_input.cpp
    m_matrix.cpp
    #m_matrixn.cpp
    m_mem.cpp
    #m_midi.cpp
    #m_movie.cpp
    m_mt_rand.cpp
    m_numath.cpp
    #m_perf.cpp
    m_quat.cpp
    #m_sagger.cpp
    m_script.cpp
    m_state.cpp
    m_stdcolors.cpp
    #m_tm.cpp
    m_txt32.cpp
    #m_utils.cpp
    m_vid.cpp
    #m_vid_ddraw.cpp
    #m_vid_dx9.cpp
    #m_vid_gdi.cpp
    m_wh.cpp
    m_win.cpp
    #n_deflate.cpp
    #ring2.cpp

    fileSystemInit.cpp
    m_asmmacros.cpp
)

if(MSVC)
    add_compile_options(/MP)
endif()

set_source_files_properties(LodePNG/lodepng.cpp PROPERTIES
    COMPILE_OPTIONS "-Wno-dangling-else"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
target_include_directories(${PROJECT_NAME} PRIVATE .)
target_include_directories(${PROJECT_NAME} PRIVATE C:/SDL3/include)
