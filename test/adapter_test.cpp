// Copyright (c) 2026 Qualcomm Innovation Center, Inc. All rights reserved.
// SPDX-License-Identifier: BSD-3-Clause-Clear

#include <future>

#include "dmabuf_transport/type/image.hpp"
#include "dmabuf_transport/type/point_cloud2.hpp"
#include "gtest/gtest.h"

using Image = dmabuf_transport::type::Image;
using PointCloud = dmabuf_transport::type::PointCloud2;

TEST(DmaAdapter, ImageHandlesAbsentBuffer)
{
  Image source{};
  source.header.frame_id = "camera";
  source.width = 2;
  source.height = 3;
  source.encoding = "rgb8";
  source.step = 6;
  sensor_msgs::msg::Image result;
  rclcpp::TypeAdapter<Image, sensor_msgs::msg::Image>::convert_to_ros_message(source, result);
  EXPECT_EQ(result.header, source.header);
  EXPECT_EQ(result.width, source.width);
  EXPECT_EQ(result.height, source.height);
  EXPECT_EQ(result.encoding, source.encoding);
  EXPECT_EQ(result.step, source.step);
  EXPECT_TRUE(result.data.empty());
}

TEST(DmaAdapter, PointCloudHandlesAbsentBufferBeforeReadingSize)
{
  PointCloud source{};
  source.header.frame_id = "lidar";
  source.width = 2;
  source.height = 1;
  source.point_step = 12;
  source.row_step = 24;
  source.is_dense = true;
  sensor_msgs::msg::PointCloud2 result;
  rclcpp::TypeAdapter<PointCloud, sensor_msgs::msg::PointCloud2>::convert_to_ros_message(
      source, result);
  EXPECT_EQ(result.header, source.header);
  EXPECT_EQ(result.width, source.width);
  EXPECT_EQ(result.height, source.height);
  EXPECT_EQ(result.point_step, source.point_step);
  EXPECT_EQ(result.row_step, source.row_step);
  EXPECT_EQ(result.is_dense, source.is_dense);
  EXPECT_TRUE(result.data.empty());
}

template <typename Message>
void check_intra_process_ownership()
{
  auto context = std::make_shared<rclcpp::Context>();
  context->init(0, nullptr);
  rclcpp::NodeOptions options;
  options.context(context).use_intra_process_comms(true);
  auto node = std::make_shared<rclcpp::Node>("dma_ownership_test", options);
  std::promise<Message> received;
  auto future = received.get_future();
  auto sub = node->create_subscription<Message>("dma_ownership", 10,
      [&received](const std::shared_ptr<const Message> msg) { received.set_value(*msg); });
  auto pub = node->create_publisher<Message>("dma_ownership", 10);
  auto msg = std::make_unique<Message>();
  msg->header.frame_id = "synthetic";
  msg->width = 2;
  msg->height = 1;
  // This sentinel only tests object ownership; no kernel DMA operation is
  // invoked.
  auto buffer = std::make_shared<lib_mem_dmabuf::DmaBuffer>(-1, 24);
  buffer->set_auto_release(false);
  msg->dmabuf = buffer;
  rclcpp::ExecutorOptions executor_options;
  executor_options.context = context;
  rclcpp::executors::SingleThreadedExecutor executor(executor_options);
  executor.add_node(node);
  pub->publish(std::move(msg));
  const auto status = executor.spin_until_future_complete(future, std::chrono::seconds(5));
  EXPECT_EQ(status, rclcpp::FutureReturnCode::SUCCESS);
  if (status == rclcpp::FutureReturnCode::SUCCESS) {
    const auto actual = future.get();
    EXPECT_EQ(actual.header.frame_id, "synthetic");
    EXPECT_EQ(actual.width, 2u);
    EXPECT_EQ(actual.height, 1u);
    EXPECT_EQ(actual.dmabuf, buffer);
  }
  executor.remove_node(node);
  context->shutdown("test complete");
}

TEST(DmaTransport, ImageSharesBufferObjectIntraProcess)
{
  check_intra_process_ownership<Image>();
}

TEST(DmaTransport, PointCloudSharesBufferObjectIntraProcess)
{
  check_intra_process_ownership<PointCloud>();
}
