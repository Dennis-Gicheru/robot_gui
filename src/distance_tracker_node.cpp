#include <ros/ros.h>
#include <nav_msgs/Odometry.h>
#include <std_srvs/Trigger.h>
#include <cmath>

class DistanceTracker {
private:
    ros::NodeHandle nh;
    ros::Subscriber odom_sub;
    ros::ServiceServer service_server;

    double total_distance = 0.0;
    double last_x = 0.0;
    double last_y = 0.0;
    bool first_run = true;

public:
    DistanceTracker() {
        // Subscribe to the odometry topic
        odom_sub = nh.subscribe("/cooper_1/odom", 10, &DistanceTracker::odomCallback, this);
        
        // Create the service server
        service_server = nh.advertiseService("/get_distance", &DistanceTracker::serviceCallback, this);
        
        ROS_INFO("Distance Tracker Service /get_distance is now online.");
    }

    void odomCallback(const nav_msgs::Odometry::ConstPtr& msg) {
        double current_x = msg->pose.pose.position.x;
        double current_y = msg->pose.pose.position.y;

        if (first_run) {
            last_x = current_x;
            last_y = current_y;
            first_run = false;
            return;
        }

        // Euclidean distance formula: sqrt((x2-x1)^2 + (y2-y1)^2)
        double distance_increment = std::sqrt(std::pow(current_x - last_x, 2) + 
                                              std::pow(current_y - last_y, 2));

        
        if (distance_increment > 0.005) {
            total_distance += distance_increment;
            last_x = current_x;
            last_y = current_y;
        }
    }

    bool serviceCallback(std_srvs::Trigger::Request &req, std_srvs::Trigger::Response &res) {
        res.success = true;
        // The message is the distance converted to a string
        res.message = "Total Distance: " + std::to_string(total_distance) + " meters";
        return true;
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "distance_tracker_node");
    DistanceTracker tracker;
    ros::spin();
    return 0;
}