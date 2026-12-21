<div align="center">
  <h1>Dmabuf Transport</h1>
  <p align="center">
  </p>
  <p>dmabuf_transport is a package for zero-copy transport of ROS messages using Linux dma-buf file descriptors.</p>

  <a href="https://ubuntu.com/download/qualcomm-iot" target="_blank"><img src="https://img.shields.io/badge/Qualcomm%20Ubuntu-E95420?style=for-the-badge&logo=ubuntu&logoColor=white" alt="Qualcomm Ubuntu"></a>
  <a href="https://docs.ros.org/en/lyrical/" target="_blank"><img src="https://img.shields.io/badge/ROS%20Lyrical-1c428a?style=for-the-badge&logo=ros&logoColor=white" alt="Lyrical"></a>

</div>

> [!NOTE]
> This repository targets ROS 2 Lyrical.
> Building requires CMake 3.20+ and a compiler with C17 / C++20 support (the default on Lyrical).

---

## 👋 Overview

[Dmabuf Transport](https://github.com/qualcomm-qrb-ros/dmabuf_transport) provides a way to share data between different hardware accelerators and different ROS nodes with zero-copy.

When ROS nodes send data with supported types, they send dma-buf descriptors (fd) instead of the data itself.

It is built on ROS 2 [Type Adaption](https://ros.org/reps/rep-2007.html), which allows us to define methods for serializing directly to the user-requested type and/or using that type in intra-process communication.

<div align="center">
  <img src="./docs/assets/architecture.png" alt="architecture">
</div>

Dmabuf descriptors can be transported between multiple ROS nodes and are zero-copy accessible by multiple hardware accelerators, such as GPUs and DSPs.

> [!Note]
> This package need Linux kernel 5.12+ and ROS Humble later version.

<br>

## 🔎 Table of contents
  * [Supported types](#-supported-types)
  * [Supported targets](#-supported-targets)
  * [Installation](#-installation)
  * [Usage](#-usage)
  * [Build from source](#%E2%80%8D-build-from-source)
  * [Contributing](#-contributing)
  * [Contributors](#%EF%B8%8F-contributors)
  * [License](#-license)

## ⚓ Supported types

| QRB ROS Transport Type          | ROS Interfaces          |
| :------------------------------- | :----------------------- |
| [dmabuf_transport::type::Image](./include/dmabuf_transport/type/image.hpp) | [sensor_msgs::msg::Image](https://github.com/ros2/common_interfaces/blob/rolling/sensor_msgs/msg/Image.msg) |
| [dmabuf_transport::type::PointCloud2](./include/dmabuf_transport/type/point_cloud2.hpp) | [sensor_msgs::msg::PointCloud2](https://github.com/ros2/common_interfaces/blob/rolling/sensor_msgs/msg/PointCloud2.msg) |

## 🎯 Supported targets

<table >
  <tr>
    <th>Development Hardware</th>
    <td>Qualcomm Dragonwing™ IQ-9075 EVK</td>
  </tr>
  <tr>
    <th>Hardware Overview</th>
    <th><a href="https://www.qualcomm.com/products/internet-of-things/industrial-processors/iq9-series/iq-9075"><img src="https://s7s1.scene7.com/is/image/dmqualcommprod/dragonwing-IQ-9075-EVK?$QC_Responsive$&fmt=png-alpha" width="160"></a></th>
  </tr>
</table>

---

## ✨ Installation

> [!IMPORTANT]
> **PREREQUISITES**: The following steps need to be run on **Qualcomm Ubuntu** and **ROS Lyrical**.<br>
> Refer to [Install Ubuntu on Qualcomm IoT Platforms](https://ubuntu.com/download/qualcomm-iot) and [Install ROS Lyrical](https://docs.ros.org/en/lyrical/index.html) to set up your environment. <br>
> For Qualcomm Linux, please check out the [Qualcomm Intelligent Robotics Product SDK](https://docs.qualcomm.com/bundle/publicresource/topics/80-70018-265/introduction_1.html?vproduct=1601111740013072&version=1.4&facet=Qualcomm%20Intelligent%20Robotics%20Product%20(QIRP)%20SDK) documents.

Add Qualcomm IOT PPA for Ubuntu:

```bash
sudo add-apt-repository ppa:ubuntu-qcom-iot/qirp
sudo apt update
```

Install Debian package:

```bash
sudo apt install ros-lyrical-dmabuf-transport
```

## 🚀 Usage

This section shows how to use `dmabuf_transport` in your projects, Here, we use `dmabuf_transport::type::Image` as an example.

Add the dependencies in your `package.xml`:

```xml
<depend>dmabuf_transport</depend>
```

Use `ament_cmake_auto` to find dependencies in your `CMakeLists.txt`:

```cmake
find_package(ament_cmake_auto REQUIRED)
ament_auto_find_build_dependencies()
```

<details open><summary>Using adapted types in your ROS node</summary>

```c++
#include "dmabuf_transport/type/image.hpp"

// Create message
auto msg = std::make_unique<dmabuf_transport::type::Image>();
msg->header = std_msgs::msg::Header();
msg->width = width;
msg->height = height;
msg->encoding = "rgb8";

// Allocate dmabuf for message
auto dmabuf = lib_mem_dmabuf::DmaBuffer::alloc(size, "/dev/dma_heap/system");
// ... set data to dmabuf
msg->dmabuf = dmabuf;

// Publish message
pub->publish(std::move(msg));
```
</details>

---

## 👨‍💻 Build from source

### Dependencies
Install dependencies:

```shell
sudo add-apt-repository ppa:ubuntu-qcom-iot/qirp
sudo apt update

sudo apt install \
  ros-lyrical-ros-core \
  ros-dev-tools \
  ros-lyrical-sensor-msgs \
  ros-lyrical-lib-mem-dmabuf \
```

### Build
Download the source code and build it with colcon

```bash
source /opt/ros/lyrical/setup.bash
git clone https://github.com/qualcomm-qrb-ros/dmabuf_transport.git
colcon build
```

## 🤝 Contributing

We love community contributions! Get started by reading our [CONTRIBUTING.md](CONTRIBUTING.md).<br>
Feel free to create an issue for bug report, feature requests or any discussion💡.

## ❤️ Contributors

Thanks to all our contributors who have helped make this project better!

<table>
  <tr>
    <td align="center"><a href="https://github.com/penww"><img src="https://avatars.githubusercontent.com/u/97950764?v=4" width="100" height="100" alt="penww"/><br /><sub><b>penww</b></sub></a></td>
    <td align="center"><a href="https://github.com/jiaxshi"><img src="https://avatars.githubusercontent.com/u/147487233?v=4" width="100" height="100" alt="jiaxshi"/><br /><sub><b>jiaxshi</b></sub></a></td>
    <td align="center"><a href="https://github.com/quic-zhaoyuan"><img src="https://avatars.githubusercontent.com/u/164289792?v=4" width="100" height="100" alt="quic-zhaoyuan"/><br /><sub><b>quic-zhaoyuan</b></sub></a></td>
  </tr>
</table>

## 📜 License

Project is licensed under the [BSD-3-Clause](https://spdx.org/licenses/BSD-3-Clause.html) License. See [LICENSE](./LICENSE) for the full license text.

## Automated tests and manual DMA examples

After building and sourcing the workspace, run:

```bash
colcon test --packages-select dmabuf_transport --return-code-on-test-failure
colcon test-result --verbose
```

The automated tests check absent-buffer handling and bounded intra-process
ownership transfer for Image and PointCloud2. The ownership tests use a sentinel
buffer object and do not allocate, map or synchronize a kernel DMA buffer.
They therefore run without `/dev/dma_heap/system` or QNN, and do not establish
hardware DMA correctness or performance.

The `dmabuf_transport_image_test_pub/sub` and
`dmabuf_transport_point_cloud2_test_pub/sub` executables remain available when
`BUILD_TESTING` is enabled. They are manual examples, not GTests: run each pair
on a device with `/dev/dma_heap/system`, using `ros2 run dmabuf_transport <executable>`,
and stop them with Ctrl+C. Actual DMA payload transfer still requires target-device
validation.
