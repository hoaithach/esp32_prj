# Tầng services: dùng chung giữa các app (Clock, AudioOut, Settings, Ble...).
# Hiện mới có interface IApp; các service sẽ thêm dần theo từng mốc.
idf_component_register(
    INCLUDE_DIRS "include"
)
