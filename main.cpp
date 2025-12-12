#include "ImageGenerator.h"
#include "InputMonitor.h"
/* OpenCV Coordinate
 * -------------------------------->  : axis X aka cols
 * |
 * |
 * |
 * |
 *\ /  : axis Y aka rows
 */
int main() {
    // cv::Mat result;
    // ImageGenerator imageGenerator("font3.ttf", "c", "sherri");
    // imageGenerator.processImage(result, "666Test魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判魔法少女的魔女审判");
    // imageGenerator.dbgShowImage(result);
    InputMonitor monitor("font3.ttf", "c", "sherri");
    monitor.run();
    return 0;
}