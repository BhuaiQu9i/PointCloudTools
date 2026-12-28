/**
 * @file read_pcd.cpp
 * @brief 读取PCD格式点云并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 读取PCD点云文件
 * 2. 获取点云数量
 * 3. 可视化点云
 *
 * @input  data/cube.pcd
 * @dependency PCL 1.14.1
 */

#include <iostream>
#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "data/cube.pcd";

    if(pcl::io::loadPCDFile<pcl::PointXYZ>(file_path, *cloud) == -1){
        cerr << "Fail to load PCD file!" << endl;
        return -1;
    }

    cout << "Successfully loaded PCD file!" << endl;
    cout << "Point count:" << cloud->size() << endl;
    cout << "Width:" << cloud->width << endl;
    cout << "Height:" << cloud->height <<endl; 

    pcl::visualization::PCLVisualizer viewer("PCD Viewer");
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
