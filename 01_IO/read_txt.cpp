/**
 * @file read_txt.cpp
 * @brief 读取TXT格式点云（x y z）并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 按行读取TXT点云文件
 * 2. 获取点云数量
 * 3. 可视化点云
 *
 * @input  data/cloud.txt
 * @dependency PCL 1.14.1
 */
#include <iostream>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "";

    if(pcl::io::loadTXTFile<pcl::PointXYZ>(file_path, *cloud) == -1){
        cerr << "Fail read TXT file" << endl;
        return -1;
    }
}