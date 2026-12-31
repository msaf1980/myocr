#----------------- Executable target myocr_exe --------------------------------
set(
    myocr_LIBS
    ${OPTS_APP_LIBS}
    Qt6::Core Qt6::Widgets Qt6::Gui
)

set(
    myocr_SRC
    main.cpp
    pages/Page.cpp    
    widgets/QImageRender.cpp
    widgets/QImageSelector.cpp
    widgets/QTableSelector.cpp
    gui/MainWindow.cpp
    gui/ProjectArea.cpp
    utils/points.cpp
)

add_executable(myocr_exe ${myocr_SRC})
add_executable(myocr::exe ALIAS myocr_exe)

set_target_properties(
    myocr_exe PROPERTIES
    OUTPUT_NAME myocr
    EXPORT_NAME myocr_exe
)

target_include_directories(myocr_exe PRIVATE .)

#target_compile_features(myocr_exe PRIVATE ${CXX_COMPILE_FEATURES})
target_link_libraries(myocr_exe PRIVATE ${myocr_LIBS})

install(
    TARGETS myocr_exe
    COMPONENT Runtime
)

#----------------- Executable target myocr_exe --------------------------------
