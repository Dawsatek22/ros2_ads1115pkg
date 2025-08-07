
# this is a node to receive ads1115 analog value with ros2 jazzy
# The node executable is sub
from time import sleep # for sleep function
# this are the main libraries
import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32
import board
import pwmio

led = pwmio.PWMOut(board.D17, frequency=5000, duty_cycle=0)

class Adssubscriber(Node):

    def __init__(self):
        super().__init__('motor_subscriber')
        self.subscription = self.create_subscription(
          Int32(),
            'topic',
            self.listener_callback,
            10)
        self.subscription  # prevent unused variable warning

    def listener_callback(self, msg):
        self.get_logger().info('I heard: "%i"' % msg.data) 
        # here the motors changes position depending on the publisher value received
        if msg.data <= 1:
            msg.data  = 0
        led.duty_cycle = msg.data
            
        
            
        
#the rest is just the node spinning

def main(args=None):
    rclpy.init(args=args)

    adssubscriber = Adssubscriber()

    rclpy.spin(adssubscriber)

    # Destroy the node explicitly
    # (optional - otherwise it will be done automatically
    # when the garbage collector destroys the node object)
    adssubscriber.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()