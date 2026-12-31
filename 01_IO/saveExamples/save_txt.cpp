/**
 * @file save_txt.cpp
 * @brief 保存TXT格式点云（x y z）并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 生成球体表面点云
 * 2. 设置点云元信息并保存为TXT格式文件
 * 3. 输出点云元信息并进行可视化
 *
 * @output data/sphere.txt
 * @dependency PCL 1.14.1
 */

 #include <cmath>
 #include <cstdint>
 #include <fstream>
 #include <iomanip>
 #include <iostream>
 #include <limits>
 #include <string>
 #include <pcl/point_cloud.h>
 #include <pcl/point_types.h>
 #include <pcl/visualization/pcl_visualizer.h>

 using namespace std;

 int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "data/sphere.txt";

    const float pi = acos(-1.0f);
    float radius = 0.5f;
    int latitude = 36;
    int longitude = 72;

    for(int i=1; i<latitude; ++i){
        float theta = pi * i / latitude;

        for(int j=0;j<longitude; ++j){
            float phi = 2.0f * pi * j / longitude;

            pcl::PointXYZ pt;
            pt.x = radius * sin(theta) * cos(phi);
            pt.y = radius * sin(theta) * sin(phi);
            pt.z = radius * cos(theta);

            cloud -> push_back(pt);
        }
    }

    cloud->push_back(pcl::PointXYZ(0.0f, 0.0f, radius));
    cloud->push_back(pcl::PointXYZ(0.0f, 0.0f, -radius));

    if(cloud->empty()){
        cerr << "No points to save" << endl;
        return -1;
    }

    cloud->width = static_cast<uint32_t>(cloud->size());
    cloud->height = 1;
    cloud->is_dense = true;
 }