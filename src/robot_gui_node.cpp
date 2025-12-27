#include <ros/ros.h>
#include <robotinfo_msgs/RobotInfo10Fields.h>
#include <geometry_msgs/Twist.h>
#include <nav_msgs/Odometry.h> // New: For Position
#include <opencv2/highgui/highgui.hpp>

#define CVUI_IMPLEMENTATION
#include "robot_gui/cvui.h"

class RobotGUI {
private:
    ros::NodeHandle nh;
    ros::Subscriber info_sub;
    ros::Subscriber odom_sub; // New
    ros::Publisher cmd_pub;

    std::string display_text = "No Data Received";
    geometry_msgs::Twist twist_msg;
    nav_msgs::Odometry current_odom; // Stores latest position

public:
    RobotGUI() {
        info_sub = nh.subscribe("/robot_info", 10, &RobotGUI::infoCallback, this);
        odom_sub = nh.subscribe("/cooper_1/odom", 10, &RobotGUI::odomCallback, this);
        cmd_pub = nh.advertise<geometry_msgs::Twist>("/cooper_1/cmd_vel", 10);
        
        cvui::init("Robot Control Center");
        
        twist_msg.linear.x = 0.0;
        twist_msg.angular.z = 0.0;
    }

    void infoCallback(const robotinfo_msgs::RobotInfo10Fields::ConstPtr& msg) {
        display_text = msg->data_field_01; 
    }

    // New: Update current odom data
    void odomCallback(const nav_msgs::Odometry::ConstPtr& msg) {
        current_odom = *msg;
    }

    void run() {
        // Window size increased to fit new info
        cv::Mat frame = cv::Mat(750, 450, CV_8UC3);

        while (ros::ok()) {
            frame = cv::Scalar(49, 52, 49);

            // --- TELEOPERATION & VELOCITY DISPLAY ---
            cvui::window(frame, 20, 140, 410, 280, "Teleoperation & Velocities");
            
            // Buttons...
            if (cvui::button(frame, 160, 180, "  Forward  ")) twist_msg.linear.x += 0.1;
            if (cvui::button(frame, 160, 280, "  Backward ")) twist_msg.linear.x -= 0.1;
            if (cvui::button(frame, 60, 230, " Left ")) twist_msg.angular.z += 0.1;
            if (cvui::button(frame, 260, 230, " Right ")) twist_msg.angular.z -= 0.1;
            if (cvui::button(frame, 160, 230, " STOP ", 0.4, 0xff0000)) {
                twist_msg.linear.x = 0.0; twist_msg.angular.z = 0.0;
            }

            // Specification: Display Current Velocities
            cvui::printf(frame, 40, 360, 0.4, 0x00ffff, "Linear Velocity: %.2f m/s", twist_msg.linear.x);
            cvui::printf(frame, 40, 385, 0.4, 0x00ffff, "Angular Velocity: %.2f rad/s", twist_msg.angular.z);

            // --- Specification: ROBOT POSITION ---
            cvui::window(frame, 20, 440, 410, 100, "Robot Position (Odometry)");
            cvui::printf(frame, 40, 480, 0.4, 0x00ff00, "X: %.2f", current_odom.pose.pose.position.x);
            cvui::printf(frame, 170, 480, 0.4, 0x00ff00, "Y: %.2f", current_odom.pose.pose.position.y);
            cvui::printf(frame, 300, 480, 0.4, 0x00ff00, "Z: %.2f", current_odom.pose.pose.position.z);

            cmd_pub.publish(twist_msg);
            cvui::update();
            cv::imshow("Robot Control Center", frame);
            if (cv::waitKey(20) == 27) break;
            ros::spinOnce();
        }
    }
};