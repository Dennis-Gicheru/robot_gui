#include <ros/ros.h>
#include <robotinfo_msgs/RobotInfo10Fields.h> 
#include <opencv2/highgui/highgui.hpp>

#define CVUI_IMPLEMENTATION
#include "robot_gui/cvui.h"

class RobotGUI {
private:
    ros::NodeHandle nh;
    ros::Subscriber info_sub;
    std::string display_text = "No Data Received";

public:
    RobotGUI() {
       
        info_sub = nh.subscribe("/robot_info", 10, &RobotGUI::infoCallback, this);
        cvui::init("Robot Control Center");
    }

    void infoCallback(const robotinfo_msgs::RobotInfo10Fields::ConstPtr& msg) {
      
        display_text = msg->data_field_01; 
    }

    void run() {
        cv::Mat frame = cv::Mat(300, 500, CV_8UC3);

        while (ros::ok()) {
            frame = cv::Scalar(49, 52, 49);

            cvui::window(frame, 50, 50, 400, 150, "General Robot Info");
            cvui::printf(frame, 70, 100, 0.4, 0xffffff, "Status: %s", display_text.c_str());

            cvui::update();
            cv::imshow("Robot Control Center", frame);

            if (cv::waitKey(20) == 27) break;
            ros::spinOnce();
        }
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "robot_gui_node");
    RobotGUI gui;
    gui.run();
    return 0;
}