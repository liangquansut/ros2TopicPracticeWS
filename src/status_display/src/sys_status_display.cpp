#include <QApplication>
#include <QLabel>
#include <QString>
#include <QTimer>
#include <sstream>
#include "rclcpp/rclcpp.hpp"
#include "status_interfaces/msg/system_status.hpp"

using SystemStatus = status_interfaces::msg::SystemStatus;

class SystemStatusDisplay : public rclcpp::Node
{
public:
  SystemStatusDisplay() : Node("system_status_display")
  {
    subscription_ = this->create_subscription<SystemStatus>(
        "system_status", 10, [this](const SystemStatus::SharedPtr msg) -> void {
            label_.setText(get_qstr_from_msg(msg));
      });

      label_.setText(get_qstr_from_msg(std::make_shared<SystemStatus>()));
      label_.show();
  }

  QString get_qstr_from_msg(const SystemStatus::SharedPtr msg)
  {
    std::stringstream show_str;
    show_str << "System Status:\n"
    << " Data Time: \t" << msg->stamp.sec << "\ts\n"
    << " User Name: \t" << msg->host_name << "\t\n"
    << " CPU Percentage: \t" << msg->cpu_percent << "%\n"
    << " Memory Percentage: \t" << msg->memory_percent << "%\n"
    << " Memory Total: \t" << msg->memory_total << "MB\n"
    << " Memory Free: \t" << msg->memory_available << "MB\n"
    << " Network Received: \t" << msg->net_recv << "MB\n"
    << " Network Sent: \t" << msg->net_sent << "MB\n"
    << " ==============================\n";
    return QString::fromStdString(show_str.str());
}

private:
    rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;
    QLabel label_;
};

int main(int argc, char *argv[])
{
  rclcpp::init(argc, argv);
  QApplication app(argc, argv);
  auto node = std::make_shared<SystemStatusDisplay>();
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node);
  QTimer timer;
  QObject::connect(&timer, &QTimer::timeout, [&executor]() { executor.spin_some(); });
  timer.start(50);
  const int result = app.exec();
  timer.stop();
  rclcpp::shutdown();
  return result;
}