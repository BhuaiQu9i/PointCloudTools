/**
 * @file read_csv.cpp
 * @brief 读取CSV格式点云（x,y,z）并进行可视化
 * @project PointCloudTools
 *
 * @description
 * 1. 按行读取CSV点云文件，跳过表头/空行/注释
 * 2. 处理CRLF行尾、引号包裹字段与多余列
 * 3. 统计点云元信息并进行可视化
 *
 * @input  data/01_IO/readExamples/cube.csv
 * @dependency PCL 1.14.1
 */
#include <cctype>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <pcl/point_types.h>
#include <pcl/visualization/pcl_visualizer.h>

using namespace std;

int main(){
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(
        new pcl::PointCloud<pcl::PointXYZ>
    );

    string file_path = "data/01_IO/readExamples/cube.csv";

    ifstream ifs(file_path);
    if(!ifs.is_open()){
        cerr << "Fail to read CSV file" << endl;
        return -1;
    }

    string line;
    bool has_invalid = false;
    while(getline(ifs, line)){
        if(!line.empty() && line.back() =='\r'){
            line.pop_back();
        }

        if(line.empty() || line[0] == '#'){
            continue;
        }

        vector<string> fields;
        string field;
        bool in_quotes = false;
        for(char& ch : line){
            if(ch == '"'){
                in_quotes = !in_quotes;
            }
            else if(ch == ',' && !in_quotes){
                fields.push_back(field);
                field.clear();
            }
            else{
                field.push_back(ch);
            }
        }        
        
        fields.push_back(field);

        if(fields.size() < 3){
            continue;
        }

        for(string& f: fields){
            while(!f.empty() && isspace(static_cast<unsigned char>(f.front()))){
                f.erase(f.begin());
            }
            while(!f.empty() && isspace(static_cast<unsigned char>(f.back()))){
                 f.pop_back();
            }
            if(f.size() >= 2 && f.front() == '"' && f.back() == '"'){
                f = f.substr(1, f.size() - 2);
            }
        }

        pcl::PointXYZ pt;
        istringstream iss_x(fields[0]);
        istringstream iss_y(fields[1]);
        istringstream iss_z(fields[2]);
        char extra = '\0';
        if((iss_x >> pt.x) && !(iss_x >> extra) &&
           (iss_y >> pt.y) && !(iss_y >> extra) &&               
           (iss_z >> pt.z) && !(iss_z >> extra)){
            if(!isfinite(pt.x) || !isfinite(pt.y) || !isfinite(pt.z)){
                has_invalid = true;
            }
            cloud->push_back(pt);
        }
    }
    

        if(cloud->empty()){
            cerr << "No valid points loaded from CSV file" << endl;
            return -1;
        }

        cloud -> width = static_cast<uint32_t>(cloud->size());
        cloud -> height = 1;
        cloud -> is_dense = !has_invalid;

        cout << "Successfully loaded CSV file" << endl;
        cout << "Point count:" << cloud->size() <<endl;
        cout << "Width:" << cloud->width << endl;
        cout << "Height:" << cloud->height << endl;
        
        pcl::visualization::PCLVisualizer viewer("CSV viewer");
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