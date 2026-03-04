// #include<opencv4/opencv2/imgcodecs.hpp>
// #include<opencv4/opencv2/highgui.hpp>
// #include<opencv4/opencv2/imgcodecs.hpp>
#include<opencv2/opencv.hpp>
#include<iostream>
using namespace cv;
using namespace std;

Mat img,imgGray,imgHSV,imgBlur,imgGaussiannBlur,mask,rotated, imgCrop;
Mat imgHigh, imgHigh_Gray, imgHigh_Dil, imghigh_Erode,maskHigh;
int hmin = 0, smin = 49, vmin = 194;
int hmax = 179, smax = 255, vmax = 255;
vector<vector<Point>> contours;

// 图像旋转35度
Mat rotate(Mat img, double angleDegrees)
{
	/*计算旋转中心*/
	Point2f center(img.cols / 2.0f, img.rows / 2.0f);
	/*生成旋转矩阵*/
	/*参数：中心点、角度（正数 = 逆时针）、缩放比例（1.0 = 不缩放）*/
	Mat rotationMatrix = getRotationMatrix2D(center, angleDegrees, 1.0);

	Mat rotated;
	/*执行仿射变换*/
	warpAffine(img, rotated, rotationMatrix, img.size(),
		INTER_LINEAR, BORDER_CONSTANT, Scalar(255, 255, 255));  // 白色填充边界

	return rotated;

}

int main()
{
	string path = "/home/cody/test/opencv_project/Resources//Red_Apple.jpg";
	img = imread(path);
	// 图片太大调整一下尺寸便于查看结果,辅助编程
	resize(img, img, Size(), 0.3, 0.3);

	/*转化为灰度图*/
	cvtColor(img, imgGray, COLOR_BGR2GRAY);
	/*应用均值滤波*/
	blur(imgGray, imgBlur, Size(3, 3));
	/*应用高斯滤波*/
	GaussianBlur(imgGray, imgGaussiannBlur, Size(3, 3), 5, 0);

	/*转化为HSV图片*/
	cvtColor(img, imgHSV, COLOR_BGR2HSV);
	/*特征提取*/
	/*提取红色颜料区域*/
	Scalar lower(hmin, smin, vmin);
	Scalar upper(hmax, smax, vmax);
	inRange(imgHSV, lower, upper, mask); /*二值化*/
	vector<Vec4i> hierarchy;
	/*寻找图像中红色的外轮廓*/
	findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	/*计算轮廓的面积*/
	for (int i = 0; i < contours.size(); i++)
	{
		int area = contourArea(contours[i]);

		if (area > 1000)
		{
			cout << area << endl;
			/*寻找图像中红色的 bounding box*/
			vector<vector<Point>> conPoly(contours.size());
			vector<Rect> boundRect(contours.size());
			///*计算红色部分周长*/
			//float peri = arcLength(contours[i], true);
			//approxPolyDP(contours[i], conPoly[i], 0.02 * peri, true);
			
			// 绘制红色的外轮廓
			drawContours(img, contours, i, Scalar(0, 0, 255), 2);
			/*提取高亮颜色区域*/
			bitwise_and(img, img, imgHigh, mask);
			/*寻找图像中红色的 bounding box*/
			boundRect[i] = boundingRect(contours[i]);
			rectangle(img, boundRect[i].tl(), boundRect[i].br(), Scalar(0, 0, 255), 5);
			// 绘制文字
			putText(img, "Apple", { boundRect[i].x,boundRect[i].y - 5 }, FONT_HERSHEY_PLAIN, 2, Scalar(0, 69, 255), 2);
		}
	}

	/*对高亮颜色区域进行图形学处理*/
	cvtColor(imgHigh, imgHigh_Gray, COLOR_BGR2GRAY);
	/*二值化*/
	threshold(imgHigh_Gray, maskHigh, 127, 255, THRESH_BINARY_INV | THRESH_OTSU);
	/*创建膨胀的核,并膨胀*/
	Mat kernel = getStructuringElement(MORPH_RECT /*定义类型或形状。这里指矩形*/, Size(5, 5));
	dilate(maskHigh, imgHigh_Dil, kernel);
	/*腐蚀*/
	erode(maskHigh, imghigh_Erode, kernel);
	
	/*进行漫水处理*/
	// 1. 创建掩码
	Mat mask02 = Mat::zeros(imghigh_Erode.rows + 2, imghigh_Erode.cols + 2, CV_8UC1);
	// 2. 设置填充颜色和容差范围
	Point seedPoint = Point(5, 5); // 假设的种子点坐标
	Scalar newVal(100); // 填充的颜色
	// 颜色容差：种子点的BGR值 减去/加上 这个值构成的范围
	Scalar loDiff(30);
	Scalar upDiff(30);
	// 3. 执行填充
	int flags = 4 | FLOODFILL_FIXED_RANGE | (1 << 8);; // 4邻域 + 固定范围模式
	floodFill(imghigh_Erode, mask02, seedPoint, newVal, 0, loDiff, upDiff, flags);


	Mat rotated = rotate(img, 35.0);
	Rect roi(0, 0, img.cols / 2, img.rows / 2);
	Mat imgCrop = img(roi);

	imshow("Image", img);
	imwrite("/home/cody/test/opencv_project/result/img.png", img);
	imshow("Image imgCrop", imgCrop);
	imwrite("/home/cody/test/opencv_project/result/imgCrop.png", imgCrop);
	imshow("Image Rotate", rotated);
	imwrite("/home/cody/test/opencv_project/result/rotated.png", rotated);
	imshow("Image mask", mask);
	imshow("高亮颜色区域", imgHigh);
	imwrite("/home/cody/test/opencv_project/result/imgHigh.png", imgHigh);
	imshow("Image imghigh_Erode", imghigh_Erode);
	imwrite("/home/cody/test/opencv_project/result/imghigh_Erode.png" , imghigh_Erode);
	waitKey(0);

	return 0;
}