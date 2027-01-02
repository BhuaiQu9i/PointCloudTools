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
 * @input  data/01_IO/readExamples/cube.txt
 * @dependency PCL 1.14.1
 */
#include <fstream>
#include <iostream>
#include <sstream>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "data/01_IO/readExamples/cube.txt";

    ifstream ifs(file_path);
    if(!ifs.is_open()){
        cerr << "Fail to open TXT file" << endl;
        return -1;
    }

    string line;
    while(getline(ifs, line)){
        if(line.empty() || line[0] == '#'){
            continue;
        }

        for(char& ch :line){
            if(ch == ','){
                ch = ' ';
            }
        }

        istringstream iss(line);
        pcl::PointXYZ pt;
        if(iss >> pt.x >> pt.y >> pt.z){
            cloud->push_back(pt);
        }
    }

    if(cloud->empty()){
        cerr << "No valid points loaded from TXT file" << endl;
        return -1;
    }

    cloud->width = static_cast<uint32_t>(cloud->size());
    cloud->height = 1;
    cloud->is_dense = true;

    cout << "Successfully loaded TXT file" << endl;
    cout << "Point count" << cloud->size() << endl;
    cout << "Width:" << cloud->width << endl;
    cout << "Height:" << cloud->height << endl;

    pcl::visualization::PCLVisualizer viewer("TXT viewer");
    viewer.setBackgroundColor(0,0,0);
    viewer.addPointCloud(cloud, "cloud");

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