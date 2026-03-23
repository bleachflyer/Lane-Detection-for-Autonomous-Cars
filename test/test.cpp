/** MIT License
Copyright (c) 2017 Miguel Maestre Trueba
Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 *@copyright Copyright 2017 Miguel Maestre Trueba
 *@file test.cpp
 *@author Miguel Maestre Trueba
 *@brief Test cases for code coverage.
 */

#include <opencv2/highgui/highgui.hpp>
#include <gtest/gtest.h>
#include<iostream>
#include <string>
#include <vector>
#include "opencv2/opencv.hpp"
#include "../include/LaneDetector.hpp"

/**
 *@brief Function very similar to demo.cpp. It tests only one iteration of the algorithm for a single image.
 *@param video is a flag that selects the demo video or an image without lanes for testing purposes
 *@param frame_number gives the exact frame number of the input video
 *@return flag_plot tells if the demo has sucessfully finished
 */
int testing_lanes(int video, int frame_number) {
    LaneDetector lanedetector;  // LaneDetector class object
    cv::Mat frame;
    LaneDetectionResult result;

    // Select demo video or image without any lines
    if (video == 1) {
      cv::VideoCapture cap("project_video.mp4");
      cap.set(cv::CAP_PROP_POS_FRAMES, frame_number);
      cap.read(frame);
    } else {
        frame = cv::imread("gradient1.png");
    }

    result = lanedetector.detectLane(frame);
    return result.valid ? 0 : -1;
}

/**
 *@brief Test case to test if lane is detected and if the lane is turning left.
 */
TEST(LaneTest, lane_detected) {
  EXPECT_EQ(testing_lanes(1, 3), 0);
}

/**
 *@brief Test cases to test if lane is detected and if the lane is going straight.
 */
TEST(LaneTest, no_turn) {
  EXPECT_EQ(testing_lanes(1, 530), 0);
}

/**
 *@brief Test cases to test if lane is detected and if the lane is turning right.
 */
TEST(LaneTest, right_turn) {
  EXPECT_EQ(testing_lanes(1, 700), 0);
}

/**
 *@brief Test cases to test if lane is not detected at all.
 */
TEST(LaneTest, lane_not_detected) {
  EXPECT_EQ(testing_lanes(0, 1), -1);
}

/**
 *@brief Test case to verify ROI mask scales correctly with non-1280x720 inputs.
 */
TEST(LaneTest, dynamic_roi_mask_scales_with_frame_size) {
  LaneDetector lanedetector;
  cv::Mat synthetic_edges = cv::Mat::ones(480, 640, CV_8UC1) * 255;
  cv::Mat masked = lanedetector.mask(synthetic_edges);

  ASSERT_EQ(masked.rows, synthetic_edges.rows);
  ASSERT_EQ(masked.cols, synthetic_edges.cols);

  // Top corners should be outside ROI.
  EXPECT_EQ(masked.at<uchar>(0, 0), 0);
  EXPECT_EQ(masked.at<uchar>(0, synthetic_edges.cols - 1), 0);

  // Lower center should be inside ROI.
  EXPECT_GT(masked.at<uchar>(synthetic_edges.rows - 30, synthetic_edges.cols / 2), 0);
}
