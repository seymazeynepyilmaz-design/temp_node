# temp_node

ROS2 ile yazılmış C++ sıcaklık sensörü ve monitör düğümleri.

## Paket

- `temp_cpp_pkg`
  - `temp_sensor`: sıcaklık verisi yayınlayan düğüm
  - `temp_monitor`: bu veriyi dinleyen düğüm

## Derleme

```bash
cd ~/ros2_ws
colcon build --packages-select temp_cpp_pkg
source install/setup.bash
```

## Çalıştırma

İki ayrı terminalde:

```bash
ros2 run temp_cpp_pkg temp_sensor
```

```bash
ros2 run temp_cpp_pkg temp_monitor
```
