#include <gtest/gtest.h>
#include <EWebKit.h>
#include <EFLTestLauncher.h>

#include <Ecore.h>
#include <Eina.h>

#include <stdio.h>
#include <string.h>

using namespace EFLUnitTests;

static char* getDummyLocalFileUrl()
{
    const char htmlFilePath[] = "/mnt/ums/Downloads/Others/unittest.html";
    const char htmlFileData[] = "<html><body><p>UNIT TESTS : WAC CAMERA</p></body></html>";

    static char* fileUrl = 0;

    FILE* fp = 0;

    fp = fopen(htmlFilePath, "r");
    if (!fp) {
        fp = fopen(htmlFilePath, "w");
        fwrite(htmlFileData, 1, strlen(htmlFileData), fp);
    }
    fclose(fp);

    if (!fileUrl) {
        int length = strlen(htmlFilePath) + strlen("file://") + 1;
        fileUrl = (char*)malloc(length);
        memset(fileUrl, 0x00, length);
        snprintf(fileUrl, length, "file://%s", htmlFilePath);
    }
    return fileUrl;
}
/*
 * Test : ewk_view_camera_get_cameras
 */

static void onEwkCameraGetCameras(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));
    if (ewk_view_camera_get_cameras(&cameraArray)) {
        if (cameraArray.camera[0])
            ewk_view_camera_remove_camera(cameraArray.camera[0]);
        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);
        EXPECT_EQ(cameraArray.length, 2);
    } else
        EXPECT_TRUE(false);

    END_TEST();
}

TEST(DISABLED_EwkWacCameraTests, EwkWacCameraGetCamerasTest)
{
    fprintf(stderr, "##### TEST : Get Cameras\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkCameraGetCameras, "load,finished", 0);
}

/*
 * Test : ewk_view_camera_create_preview_node
 */

static void EwkWacCameraPreviewCb(JSValueRef element, void* userParam)
{
    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    EXPECT_TRUE(true);
    END_TEST();
}

static void EwkWacCameraErrorCb(int errorcode, void* userParam)
{
    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    EXPECT_TRUE(false);
    END_TEST();
}

static void onEwkWacCameraPreviewTest(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));
    fprintf(stderr, "##### 1. ewk_view_camera_get_cameras\n");
    if (ewk_view_camera_get_cameras(&cameraArray)) {
        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);
        fprintf(stderr, "##### 2. ewk_view_camera_create_preview_node\n");
        ewk_view_camera_create_preview_node(cameraArray.camera[0], webView,
                                            EwkWacCameraPreviewCb, EwkWacCameraErrorCb, cameraArray.camera[0]);
    } else {
        EXPECT_EQ(true, false);
        END_TEST();
    }
}

TEST(DISABLED_EwkWacCameraTests, EwkWacCameraPreviewTest)
{
    fprintf(stderr, "##### TEST : Create Preview Node\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkWacCameraPreviewTest, "load,finished", 0);
}

static void EwkWacCameraImageSuccessCb(const char* filename, void* userParam)
{
    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    fprintf(stderr, "##### filename : [%s]\n", filename);

    FILE* fp = 0;
    fp = fopen(filename, "r");

    EXPECT_NE(fp, (void*)0);

    if (fp)
        fclose(fp);
    else
        fprintf(stderr, "##### Error : the file is not exist\n", filename);

    END_TEST();
}

/*
 * Test : ewk_view_camera_capture_image
 */

static void onEwkWacCameraCaptureImageTest(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));
    fprintf(stderr, "##### 1. ewk_view_camera_get_cameras\n");
    if (ewk_view_camera_get_cameras(&cameraArray)) {
        fprintf(stderr, "##### 2. ewk_view_camera_capture_image\n");
        ewk_view_camera_capture_image(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_result.jpg", false,
                                      EwkWacCameraImageSuccessCb, EwkWacCameraErrorCb, cameraArray.camera[0]);
        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);
    } else {
        EXPECT_EQ(true, false);
        END_TEST();
    }
}


TEST(DISABLED_EwkWacCameraTests, EwkWacCameraCaptureImageTest)
{
    fprintf(stderr, "##### TEST : Capture Image\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkWacCameraCaptureImageTest, "load,finished", 0);
}

/*
 * Test : ewk_view_camera_start_video_capture, ewk_view_camera_stop_video_capture
 */

static Ecore_Timer* gRecordingVideoTimer = 0;
static const int gRecordingLimitedTime = 5;

static Eina_Bool recordingVideoTimerCallback(void *data)
{
    static int recordingTime = 0;

    recordingTime++;

    fprintf(stderr, "##### Recording ...\n");

    if (recordingTime > gRecordingLimitedTime) {
        fprintf(stderr, "##### 3. ewk_view_camera_stop_video_capture\n");
        ewk_view_camera_stop_video_capture((Camera_Object)data);
        gRecordingVideoTimer = 0;
        return EINA_FALSE;
    }

    return EINA_TRUE;
}


static void EwkWacCameraVideoSuccessCb(const char* filename, void* userParam)
{
    if (gRecordingVideoTimer > 0) {
        ecore_timer_del(gRecordingVideoTimer);
        gRecordingVideoTimer = 0;
    }

    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    fprintf(stderr, "##### filename : [%s]\n", filename);

    FILE* fp = 0;
    fp = fopen(filename, "r");

    EXPECT_NE(fp, (void*)0);

    if (fp)
        fclose(fp);
    else
        fprintf(stderr, "##### Error : the file is not exist\n", filename);

    END_TEST();
}

static void onEwkWacCameraRecordVideoTest(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));
    fprintf(stderr, "##### 1. ewk_view_camera_get_cameras\n");
    if (ewk_view_camera_get_cameras(&cameraArray)) {
        fprintf(stderr, "##### 2. ewk_view_camera_start_video_capture\n");
        ewk_view_camera_start_video_capture(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_result.mp4", false,
                                            EwkWacCameraVideoSuccessCb, EwkWacCameraErrorCb, cameraArray.camera[0]);
        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);

        gRecordingVideoTimer = ecore_timer_add(1.0, recordingVideoTimerCallback, cameraArray.camera[0]);
    } else {
        END_TEST();
        EXPECT_EQ(true, false);
    }
}

TEST(DISABLED_EwkWacCameraTests, EwkWacCameraRecordVideoTest)
{
    fprintf(stderr, "##### TEST : Record Video\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkWacCameraRecordVideoTest, "load,finished", 0);
}


/*
 * Test : ewk_view_camera_start_video_capture, ewk_view_camera_stop_video_capture
 */
static void EwkWacCameraStopVideoSuccessCb(const char* filename, void* userParam)
{
    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    fprintf(stderr, "##### success callback - Error : the success callback should not be called\n");

    EXPECT_TRUE(false);
    END_TEST();
}

static void EwkWacCameraStopErrorCb(int errorcode, void* userParam)
{
    if (userParam)
        ewk_view_camera_remove_camera((Camera_Object)userParam);

    fprintf(stderr, "##### error callback - Success : this case should call the error callback \n");

    EXPECT_TRUE(true);
    END_TEST();
}


static void onEwkWacCameraStopVideoTest(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));
    fprintf(stderr, "##### 1. ewk_view_camera_get_cameras\n");
    if (ewk_view_camera_get_cameras(&cameraArray)) {
        fprintf(stderr, "##### 2. ewk_view_camera_start_video_capture\n");
        ewk_view_camera_start_video_capture(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_result.mp4", false,
                                            EwkWacCameraStopVideoSuccessCb, EwkWacCameraStopErrorCb, cameraArray.camera[0]);
        fprintf(stderr, "##### 3. ewk_view_camera_stop_video_capture\n");
        ewk_view_camera_stop_video_capture(cameraArray.camera[0]);
        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);
    } else {
       END_TEST();
        EXPECT_EQ(true, false);
    }
}

TEST(DISABLED_EwkWacCameraTests, EwkWacCameraStopVideoTest)
{
    fprintf(stderr, "##### TEST : Record Video\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkWacCameraStopVideoTest, "load,finished", 0);
}


/*
 * Test : scenario
 *
    1. get cameras
    2. create preview node
    3. capture image (wac_camera_scenario1.jpg)
    4. capture image (wac_camera_scenario2.jpg)
    5. start video recording
    6. cancel capture image (wac_camera_scenario1.jpg)
    7. wait for 10 sec using timer
    8. stop video recording
 */


static Camera_Operation cameraOp1;
static Camera_Operation cameraOp2;
static Camera_Operation cameraOp3;
static Camera_Operation cameraOp4;

static const int gWaitingTime = 10;

static int scenarioSuccessCount = 0;


static void EwkWacCameraScenarioPreviewCb(JSValueRef element, void* userParam)
{
    fprintf(stderr, "##### success callback for ewk_view_camera_create_preview_node\n");
    scenarioSuccessCount++;
}

static void EwkWacCameraScenarioErrorCb(int errorcode, void* userParam)
{
    fprintf(stderr, "##### error callback\n");
}

static void EwkWacCameraScenarioImgSuccessCb(const char* filename, void* userParam)
{
    fprintf(stderr, "##### success callback - filename : [%s]\n", filename);

    FILE* fp = 0;
    fp = fopen(filename, "r");
    if (fp) {
        fclose(fp);
        scenarioSuccessCount++;
    } else
        fprintf(stderr, "##### Error : the file is not exist\n", filename);
}

static void EwkWacCameraScenarioVideoSuccessCb(const char* filename, void* userParam)
{
    fprintf(stderr, "##### success callback - filename : [%s]\n", filename);

    FILE* fp = 0;
    fp = fopen(filename, "r");
    if (fp) {
        fclose(fp);
        scenarioSuccessCount++;
    } else
        fprintf(stderr, "##### Error : the file is not exist\n", filename);

    EXPECT_EQ(scenarioSuccessCount, 3);
    END_TEST();
}

static Eina_Bool waitingTimerCallback(void *data)
{
    static int recordingTime = 0;

    recordingTime++;

    fprintf(stderr, "##### waiting [%d] ...\n", recordingTime);

    if (recordingTime > gWaitingTime) {
        fprintf(stderr, "##### 3. ewk_view_camera_stop_video_capture\n");
        ewk_view_camera_stop_video_capture((Camera_Object)data);
        return EINA_FALSE;
    }

    return EINA_TRUE;
}


static void onEwkWacCameraScenario01Test(void* data, Evas_Object* webView, void* eventInfo)
{
    CameraArray cameraArray;
    memset(&cameraArray, 0x00, sizeof(CameraArray));

    fprintf(stderr, "#####################################\n");
    fprintf(stderr, "# Scenario \n");
    fprintf(stderr, "# 1. get cameras\n");
    fprintf(stderr, "# 2. create preview node\n");
    fprintf(stderr, "# 3. capture image (wac_camera_scenario1.jpg)\n");
    fprintf(stderr, "# 4. capture image (wac_camera_scenario2.jpg)\n");
    fprintf(stderr, "# 5. start video recording\n");
    fprintf(stderr, "# 6. cancel capture image (wac_camera_scenario1.jpg)\n");
    fprintf(stderr, "# 7. wait for 10 sec using timer\n");
    fprintf(stderr, "# 8. stop video recording\n");
    fprintf(stderr, "#####################################\n\n");

    fprintf(stderr, "##### 1. ewk_view_camera_get_cameras\n");
    if (ewk_view_camera_get_cameras(&cameraArray)) {

        fprintf(stderr, "##### 2. ewk_view_camera_create_preview_node\n");
        cameraOp1 = ewk_view_camera_create_preview_node(cameraArray.camera[0], webView,
                                                        EwkWacCameraScenarioPreviewCb, EwkWacCameraScenarioErrorCb, cameraArray.camera[0]);

        fprintf(stderr, "##### 3. ewk_view_camera_capture_image [1]\n");
        cameraOp2 = ewk_view_camera_capture_image(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_scenario1.jpg", false,
                                                  EwkWacCameraScenarioImgSuccessCb, EwkWacCameraScenarioErrorCb, cameraArray.camera[0]);

        fprintf(stderr, "##### 4. ewk_view_camera_capture_image [2]\n");
        cameraOp3 = ewk_view_camera_capture_image(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_scenario2.jpg", false,
                                                  EwkWacCameraScenarioImgSuccessCb, EwkWacCameraScenarioErrorCb, cameraArray.camera[0]);

        fprintf(stderr, "##### 5. ewk_view_camera_start_video_capture\n");
        cameraOp4 = ewk_view_camera_start_video_capture(cameraArray.camera[0], "/mnt/ums/Downloads/Others/wac_camera_scenario.mp4", false,
                                                        EwkWacCameraScenarioVideoSuccessCb, EwkWacCameraScenarioErrorCb, cameraArray.camera[0]);

        fprintf(stderr, "##### 6. ewk_view_camera_cancel\n");
        ewk_view_camera_cancel(cameraArray.camera[0], cameraOp2);

        if (cameraArray.camera[1])
            ewk_view_camera_remove_camera(cameraArray.camera[1]);

        fprintf(stderr, "##### 7. wait for 10 sec using timer\n");
        gRecordingVideoTimer = ecore_timer_add(1.0, waitingTimerCallback, cameraArray.camera[0]);
    } else {
        END_TEST();
        EXPECT_EQ(true, false);
    }
}


TEST(DISABLED_EwkWacCameraTests, EwkWacCameraCancelTest)
{
    fprintf(stderr, "##### TEST : Cancel Record Video\n");
    RUN_TEST(getDummyLocalFileUrl(), onEwkWacCameraScenario01Test, "load,finished", 0);
}
