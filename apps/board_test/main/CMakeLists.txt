idf_component_register(
    SRCS "app_main.cpp" "board_test_app.cpp"
    INCLUDE_DIRS "."
    PRIV_REQUIRES bsp os drivers services net log
)
