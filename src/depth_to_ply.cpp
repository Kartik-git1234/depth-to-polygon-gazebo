#include <gazebo/transport/transport.hh>
#include <gazebo/gazebo_client.hh>
#include <gazebo/msgs/image_stamped.pb.h>
#include <pcl/io/ply_io.h>
#include <pcl/point_types.h>
#include <iostream>
#include <fstream>
#include <vector>

#define WIDTH 640   // Adjust according to your depth camera resolution
#define HEIGHT 480  // Adjust according to your depth camera resolution
#define FX 320.0    // Focal length in pixels (example)
#define FY 320.0    // Focal length in pixels (example)
#define CX (WIDTH / 2.0)
#define CY (HEIGHT / 2.0)

// Callback function to process depth data
void DepthImageCallback(ConstImageStampedPtr &msg) {
    int width = msg->image().width();
    int height = msg->image().height();
    const std::string &data = msg->image().data();

    if (width == 0 || height == 0 || data.empty()) {
        std::cerr << "Invalid depth data received!" << std::endl;
        return;
    }

    std::vector<float> depth_values(width * height);
    memcpy(depth_values.data(), data.data(), data.size());

    pcl::PointCloud<pcl::PointXYZ> cloud;

    for (int v = 0; v < height; ++v) {
        for (int u = 0; u < width; ++u) {
            float z = depth_values[v * width + u];

            if (z > 0 && z < 10) { // Filter out invalid depth values
                float x = (u - CX) * z / FX;
                float y = (v - CY) * z / FY;
                cloud.push_back(pcl::PointXYZ(x, y, z));
            }
        }
    }

    // Save as PLY file
    pcl::io::savePLYFileASCII("depth_output.ply", cloud);
    std::cout << "Saved PLY file: depth_output.ply" << std::endl;
}

int main(int argc, char **argv) {
    // Initialize Gazebo transport
    gazebo::client::setup(argc, argv);

    // Create a Gazebo node
    gazebo::transport::NodePtr node(new gazebo::transport::Node());
    node->Init();

    // Subscribe to the depth camera topic
    gazebo::transport::SubscriberPtr sub = node->Subscribe(
        "/gazebo/default/iris_downward_depth_camera/depth_camera/link/depth_camera/image", 
        DepthImageCallback
    );

    std::cout << "Subscribed to Gazebo depth camera topic. Waiting for messages..." << std::endl;

    // Keep running
    while (true) {
        gazebo::common::Time::MSleep(10);
    }

    // Shutdown
    gazebo::client::shutdown();
    return 0;
}
