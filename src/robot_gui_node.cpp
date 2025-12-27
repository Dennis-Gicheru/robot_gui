#include <ros/ros.h>
#include <robotinfo_msgs/RobotInfo10Fields.h>
#include <geometry_msgs/Twist.h>
#include <nav_msgs/Odometry.h>
#include <opencv2/highgui/highgui.hpp>

#define CVUI_IMPLEMENTATION
#include "robot_gui/cvui.h"

class RobotGUI {
private:
    ros::NodeHandle nh;
    ros::Subscriber info_sub;
    ros::Subscriber odom_sub;
    ros::Publisher cmd_pub;

    std::string display_text = "No Data Received";
    geometry_msgs::Twist twist_msg;
    nav_msgs::Odometry current_odom;

public:
    RobotGUI() {
        // Initialize Subscribers and Publishers
        info_sub = nh.subscribe("/robot_info", 10, &RobotGUI::infoCallback, this);
        odom_sub = nh.subscribe("/cooper_1/odom", 10, &RobotGUI::odomCallback, this);
        cmd_pub = nh.advertise<geometry_msgs::Twist>("/cooper_1/cmd_vel", 10);
        
        cvui::init("Robot Control Center");
        
        // Ensure velocities start at zero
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
        // Frame sized for Info, Teleop, and Position
        cv::Mat frame = cv::Mat(600, 450, CV_8UC3);

        while (ros::ok()) {
            frame = cv::Scalar(49, 52, 49);

            // --- 1. GENERAL INFO AREA ---
            cvui::window(frame, 20, 20, 410, 100, "General Robot Info");
            cvui::printf(frame, 40, 60, 0.4, 0xffffff, "Status: %s", display_text.c_str());

            // --- 2. TELEOPERATION & VELOCITY DISPLAY ---
            cvui::window(frame, 20, 140, 410, 280, "Teleoperation & Velocities");
            
            if (cvui::button(frame, 160, 180, "  Forward  ")) twist_msg.linear.x += 0.1;
            if (cvui::button(frame, 160, 280, "  Backward ")) twist_msg.linear.x -= 0.1;
            if (cvui::button(frame, 60, 230, " Left ")) twist_msg.angular.z += 0.1;
            if (cvui::button(frame, 260, 230, " Right ")) twist_msg.angular.z -= 0.1;
            
            // STOP button with correct parameters for color
            if (cvui::button(frame, 160, 230, " STOP ", 0.4, 0xff0000)) {
                twist_msg.linear.x = 0.0; 
                twist_msg.angular.z = 0.0;
            }

            cvui::printf(frame, 40, 360, 0.4, 0x00ffff, "Linear Velocity: %.2f m/s", twist_msg.linear.x);
            cvui::printf(frame, 40, 385, 0.4, 0x00ffff, "Angular Velocity: %.2f rad/s", twist_msg.angular.z);

            // --- 3. ROBOT POSITION (ODOMETRY) ---
            cvui::window(frame, 20, 440, 410, 120, "Robot Position (Odometry)");
            cvui::printf(frame, 40, 480, 0.4, 0x00ff00, "X: %.4f", current_odom.pose.pose.position.x);
            cvui::printf(frame, 40, 505, 0.4, 0x00ff00, "Y: %.4f", current_odom.pose.pose.position.y);
            cvui::printf(frame, 40, 530, 0.4, 0x00ff00, "Z: %.4f", current_odom.pose.pose.position.z);

            // Publish commands and update GUI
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