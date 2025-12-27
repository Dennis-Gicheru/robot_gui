#include "ros/publisher.h"
#include <ros/ros.h>
#include <robotinfo_msgs/RobotInfo10Fields.h> 
#include <opencv2/highgui/highgui.hpp>
#include <geometry_msgs/Twist.h>

#define CVUI_IMPLEMENTATION
#include "robot_gui/cvui.h"

class RobotGUI {
private:
    ros::NodeHandle nh;
    ros::Subscriber info_sub;
    ros::Publisher cmd_pub;

    std::string display_text = "No Data Received";
    geometry_msgs::Twist twist_msg;


public:
    RobotGUI() {
       
        info_sub = nh.subscribe("/robot_info", 10, &RobotGUI::infoCallback, this);

        cmd_pub = nh.advertise<geometry_msgs::Twist>("/cooper_1/cmd_vel", 10); 

        cvui::init("Robot Control Center");

        twist_msg.linear.x = 0.0;
        twist_msg.angular.z = 0.0;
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

            cvui::window(frame, 20, 140, 360, 250, "Teleoperation");

            // Linear Velocity (Increase/Decrease X)
            if (cvui::button(frame, 150, 180, "  Forward  ")) twist_msg.linear.x += 0.1;
            if (cvui::button(frame, 150, 280, "  Backward ")) twist_msg.linear.x -= 0.1;

            // Angular Velocity (Increase/Decrease Z)
            if (cvui::button(frame, 50, 230, " Left ")) twist_msg.angular.z += 0.1;
            if (cvui::button(frame, 250, 230, " Right ")) twist_msg.angular.z -= 0.1;

            // STOP BUTTON
            if (cvui::button(frame, 150, 230, " STOP ", 0.4, 0x00ff00)) {
                twist_msg.linear.x = 0.0;
                twist_msg.angular.z = 0.0;
            }

            // Display current target speeds
            cvui::printf(frame, 40, 340, 0.4, 0x00ff00, "Linear X: %.2f", twist_msg.linear.x);
            cvui::printf(frame, 220, 340, 0.4, 0x00ff00, "Angular Z: %.2f", twist_msg.angular.z);

            // Publish the command
            cmd_pub.publish(twist_msg);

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