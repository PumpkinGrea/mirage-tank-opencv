#include <opencv2/opencv.hpp>
#include <opencv2/core/utils/logger.hpp>
#include <iostream>
#include <windows.h>
using namespace std;
using namespace cv;

void showpic(string name, Mat A)
{
    Mat newpic;
    resize(A, newpic, Size(A.cols, A.rows));
    imshow(name, newpic);
}

int main()
{
    utils::logging::setLogLevel(utils::logging::LOG_LEVEL_ERROR);//只输出错误日志
    //OpenCV版本号
    cout << "OpenCV_Version: " << CV_VERSION << endl;
    //读取图片1为内图
    Mat img1 = imread("inside.jpg");
    if (img1.empty())img1 = imread("inside.png");
    else goto end1;
    if (img1.empty())img1 = imread("inside.bmp");
    else goto end1;
    if (img1.empty())img1 = imread("inside.jpeg");
    else goto end1;
    cout << "打开inside图片失败!" << endl;
    waitKey(0);
    return 0;
end1:
    //获取高度及宽度
    int weight1 = img1.cols;
    int height1 = img1.rows;
    cout << "inside宽度为" << weight1 << "像素，高度为" << height1 << "像素" << endl;

    //读取图片2为表图
    Mat img2 = imread("surface.jpg");
    if (img2.empty()) img2 = imread("surface.png");
    else goto end2;
    if (img2.empty())img2 = imread("surface.bmp");
    else goto end2;
    if (img2.empty())img2 = imread("surface.jpeg");
    else goto end2;
    cout << "打开surface图片失败!" << endl;
    waitKey(0);
    return 0;
end2:
    //获取高度及宽度
    int weight2 = img2.cols;
    int height2 = img2.rows;
    cout << "surface宽度为" << weight2 << "像素，高度为" << height2 << "像素" << endl;

    //变换为灰度图像
    Mat grey_image1;
    Mat grey_image2;
    cvtColor(img1,grey_image1,COLOR_BGR2GRAY);
    cvtColor(img2, grey_image2, COLOR_BGR2GRAY);
    resize(grey_image2, grey_image2, Size(weight1, height1));
    cout << "surface图像已缩放至inside图像大小" << endl;

    Mat tank = Mat::zeros(Size(weight1, height1),CV_8UC4);
    for (int i = 0; i < height1; i++)
    {
        for (int j = 0; j < weight1; j++)
        {
            int x = grey_image1.at<uchar>(i, j);
            int y = grey_image2.at<uchar>(i, j);
            int z = (y / 2) / ((y / 2 - x / 2 - 128) / 255.0 + 1);
            int a = y / 2 - x / 2 + 127;
            tank.at<cv::Vec4b>(i, j)[0] = z;
            tank.at<cv::Vec4b>(i, j)[1] = z;
            tank.at<cv::Vec4b>(i, j)[2] = z;
            tank.at<cv::Vec4b>(i, j)[3] = a;
        }
    }
    //输出图像
    showpic("预览", tank);
    imwrite("tank.png", tank);
    waitKey(0);
    return 0;
}
