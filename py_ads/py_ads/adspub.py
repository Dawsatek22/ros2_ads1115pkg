# this is a node to publish ads1115 analog value with ros2 jazzy
# The node executable is pub
# this are the main modules
import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32

from adafruit_simplemath import  constrain
from time import sleep
import board
import busio
i2c = busio.I2C(board.SCL, board.SDA)
import adafruit_ads1x15.ads1115 as ADS
from adafruit_ads1x15.analog_in import AnalogIn
ads = ADS.ADS1115(i2c)
chan = AnalogIn(ads, ADS.P0)

class ADSpublisher(Node):

    def __init__(self):
        super().__init__('ads_publisher')
        self.publisher_ = self.create_publisher(Int32, 'topic', 10)
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)
        self.i = 0

    def timer_callback(self):
        
        
        msg = Int32()
        msg.data = chan.value
        
        self.publisher_.publish(msg) # publish msg
        self.get_logger().info('Publishing: ads value = "%i"' % msg.data) # logs msg data
        self.i += 1
        
        

        
#the rest is just the node spinning
def main(args=None):
    rclpy.init(args=args)

    adspublisher =ADSpublisher()

    rclpy.spin( adspublisher) # and now it spins

    # Destroy the node explicitly
    # (optional - otherwise it will be done automatically
    # when the garbage collector destroys the node object)
    adspublisher.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()