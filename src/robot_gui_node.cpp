#include <ros/ros.h>
#include <robotinfo_msgs/RobotInfo10Fields.h>
#include <geometry_msgs/Twist.h>
#include <nav_msgs/Odometry.h>
#include <std_srvs/Trigger.h> // Required for the service call
#include <opencv2/highgui/highgui.hpp>

#define CVUI_IMPLEMENTATION
#include "robot_gui/cvui.h"

class RobotGUI {
private:
    ros::NodeHandle nh;
    ros::Subscriber info_sub;
    ros::Subscriber odom_sub;
    ros::Publisher cmd_pub;
    ros::ServiceClient dist_client; // Service Client

    std::string display_text = "No Data Received";
    std::string distance_val = "0.00"; 
    geometry_msgs::Twist twist_msg;
    nav_msgs::Odometry current_odom;

public:
    RobotGUI() {
        info_sub = nh.subscribe("/robot_info", 10, &RobotGUI::infoCallback, this);
        odom_sub = nh.subscribe("/cooper_1/odom", 10, &RobotGUI::odomCallback, this);
        cmd_pub = nh.advertise<geometry_msgs::Twist>("/cooper_1/cmd_vel", 10);
        
         dist_client = nh.serviceClient<std_srvs::Trigger>("/get_distance");
        
        cvui::init("Robot Control Center");
        twist_msg.linear.x = 0.0;
        twist_msg.angular.z = 0.0;
    }

    void infoCallback(const robotinfo_msgs::RobotInfo10Fields::ConstPtr& msg) {
        display_text = msg->data_field_01; 
    }

    void odomCallback(const nav_msgs::Odometry::ConstPtr& msg) {
        current_odom = *msg;
    }

    void run() {
        
        cv::Mat frame = cv::Mat(700, 450, CV_8UC3);

        while (ros::ok()) {
            frame = cv::Scalar(49, 52, 49);

            // --- 1. GENERAL INFO ---
            cvui::window(frame, 20, 20, 410, 100, "General Robot Info");
            cvui::printf(frame, 40, 60, 0.4, 0xffffff, "Status: %s", display_text.c_str());

            // --- 2. TELEOPERATION ---
            cvui::window(frame, 20, 140, 410, 250, "Teleoperation");
            if (cvui::button(frame, 160, 180, "  Forward  ")) twist_msg.linear.x += 0.1;
            if (cvui::button(frame, 160, 280, "  Backward ")) twist_msg.linear.x -= 0.1;
            if (cvui::button(frame, 60, 230, " Left ")) twist_msg.angular.z += 0.1;
            if (cvui::button(frame, 260, 230, " Right ")) twist_msg.angular.z -= 0.1;
            if (cvui::button(frame, 160, 230, " STOP ", 0.4, 0xff0000)) {
                twist_msg.linear.x = 0.0; twist_msg.angular.z = 0.0;
            }

            // --- 3. POSITION ---
            cvui::window(frame, 20, 410, 410, 120, "Robot Position");
            cvui::printf(frame, 40, 450, 0.4, 0x00ff00, "X: %.2f", current_odom.pose.pose.position.x);
            cvui::printf(frame, 40, 475, 0.4, 0x00ff00, "Y: %.2f", current_odom.pose.pose.position.y);
            cvui::printf(frame, 40, 500, 0.4, 0x00ff00, "Z: %.2f", current_odom.pose.pose.position.z);

            // --- 4. DISTANCE SERVICE BUTTON 
            cvui::window(frame, 20, 550, 410, 100, "Distance Traveled");
            if (cvui::button(frame, 40, 600, "Get Distance")) {
                std_srvs::Trigger srv;
                if (dist_client.call(srv)) {
                    distance_val = srv.response.message; 
                } else {
                    distance_val = "Service Offline";
                }
            }
            cvui::printf(frame, 200, 610, 0.4, 0xffffff, "Result: %s", distance_val.c_str());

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