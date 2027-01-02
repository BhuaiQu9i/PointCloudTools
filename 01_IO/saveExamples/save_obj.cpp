/**
 * @file save_obj.cpp
 * @brief 保存OBJ格式点云（v x y z）并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 生成球体表面点云
 * 2. 设置点云元信息并保存为OBJ格式文件
 * 3. 输出点云元信息并进行可视化
 *
 * @output data/01_IO/saveExamples/sphere.obj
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

    string file_path = "data/01_IO/saveExamples/sphere.obj";

    const float pi = acos(-1.0f);
    float radius = 0.5f;
    int latitude = 36;
    int longitude = 72;

    for(int i = 1; i<latitude; ++i){
        float theta = pi * i / latitude;

        for(int j = 0; j<longitude; ++j){
            float phi = 2.0f * pi * j / longitude;

            pcl::PointXYZ pt;
            pt.x = radius * sin(theta) * cos(phi);
            pt.y = radius * sin(theta) * sin(phi);
            pt.z = radius * cos(theta);

            cloud->push_back(pt);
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
    ofstream ofs(file_path);
    if(!ofs.is_open()){
        cerr << "Fail to open OBJ file" << endl;
        return -1;
    }

    ofs << setprecision(numeric_limits<float>::max_digits10);

    for(const pcl::PointXYZ& pt : cloud->points){
        ofs << "v " << pt.x << " "
            << pt.y << " "
            << pt.z << '\n';
    }

    ofs.close();

    if(!ofs){
        cerr << "Fail to save OBJ file" << endl;
        return -1;
    }

    cout << "Successfully saved OBJ file" << endl;
    cout << "File path:" << file_path << endl;
    cout << "Point count:" << cloud->size() << endl;
    cout << "Width:" << cloud->width << endl;
    cout << "Height:" << cloud->height << endl;
    cout << "Is dense:" << boolalpha << cloud->is_dense << endl;

    pcl::visualization::PCLVisualizer viewer("OBJ viewer");
    viewer.setBackgroundColor(0,0,0);
    viewer.addPointCloud(cloud, "cloud");

    viewer.setPointCloudRenderingProperties(
        pcl::visualization::PCL_VISUALIZER_POINT_SIZE,
        2,
        "cloud"
    );

    viewer.addCoordinateSystem(0.1);
    viewer.resetCamera();
    viewer.spin();
    return 0;
}
