/**
 * @file pcd2ply.cpp
 * @brief 将PCD格式的XYZ点云转换为PLY格式并校验转换结果
 * @project PointCloudTools
 *
 * @description
 * 1. 读取PCD点云文件
 * 2. 保存为ASCII格式的PLY文件
 * 3. 重新读取PLY文件，比较点数并计算最大坐标偏差
 *
 * @input  data/01_IO/readExamples/cube.pcd
 * @output data/01_IO/convertExamples/cubeFromPCD.ply
 * @dependency PCL 1.14.1
 */

#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>
#include <pcl/common/distances.h>
#include <pcl/io/pcd_io.h>
#include <pcl/io/ply_io.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr pcd_cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    pcl::PointCloud<pcl::PointXYZ>::Ptr ply_cloud(
        new pcl:: PointCloud<pcl::PointXYZ>
    );

    string input_path = "data/01_IO/readExamples/cube.pcd";
    string output_path = "data/01_IO/convertExamples/cubeFromPCD.ply";

    if(pcl::io::loadPCDFile(input_path, *pcd_cloud) < 0){
        cerr << "Fail to load PCD file:" << input_path << endl;
        return -1;
    }

    error_code ec;
    filesystem::create_directories(
        filesystem::path(output_path).parent_path(), ec
    );

    if(ec){
        cerr << "Fail to create output direcetory:"
             << ec.message() << endl;
        return -1;
    }

    pcl::PLYWriter writer;

    const bool binary = false;
    const bool use_camera = false;

    if(writer.write(output_path, *pcd_cloud, binary, use_camera) < 0){
        cerr << "Fail to save PLY file:" << output_path << endl;
        return -1;
    }

    if(pcl::io::loadPLYFile(output_path, *ply_cloud)<0){
        cerr << "Fail to load PLY file:" << output_path << endl;
        return -1;
    }

    if(pcd_cloud->size() != ply_cloud->size()){
        cerr << "Point count mismatch" << endl;
        return -1;
    }

    float max_error = 0.0f;

    for(size_t i=0; i<pcd_cloud->size(); ++i){
        float error = pcl::euclideanDistance(
            pcd_cloud->points[i],
            ply_cloud->points[i]
        );

        if(!isfinite(error)){
            cerr << "Invalid distance at point" << i << endl;
            return -1;
        }

        if(error > max_error){
            max_error = error;
        }
    }

    cout << "Successfully converted PCD to PLY" << endl;
    cout << "Input path:"  << input_path << endl;
    cout << "Output path:"<< output_path << endl;
    cout << "Max point distance:" << max_error << endl;

    return 0;
}
