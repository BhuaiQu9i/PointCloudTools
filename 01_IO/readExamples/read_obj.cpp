/**
 * @file read_obj.cpp
 * @brief 读取OBJ格式点云/模型并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 读取OBJ文件
 * 2. 获取点云数量
 * 3. 可视化点云
 *
 * @input  data/01_IO/readExamples/cube.obj
 * @dependency PCL 1.14.1
 */
#include <iostream>
#include <pcl/io/obj_io.h>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "data/01_IO/readExamples/cube.obj";

    if(pcl::io::loadOBJFile<pcl::PointXYZ>(file_path, *cloud) == -1){
        cerr << "Fail to read OBJ file" << endl;
        return -1;
    }

    cout << "Successfully load OBJ file" << endl;
    cout << "Point count:" << cloud->size() << endl;
    cout << "Width:" << cloud->width << endl;
    cout << "Height:" << cloud->height << endl; 

    pcl::visualization::PCLVisualizer viewer("OBJ viewer");
    viewer.setBackgroundColor(0,0,0);
    viewer.addPointCloud<pcl::PointXYZ>(cloud, "cloud");

    viewer.setPointCloudRenderingProperties(
        pcl::visualization::PCL_VISUALIZER_POINT_SIZE,
        2,
        "cloud"
    );

    viewer.addCoordinateSystem(0.1);
    viewer.setCameraPosition(3.5, -5.0, 3.0, 0, 0, 0, 0, 0, 1);
    viewer.spin();
    return 0;
}
