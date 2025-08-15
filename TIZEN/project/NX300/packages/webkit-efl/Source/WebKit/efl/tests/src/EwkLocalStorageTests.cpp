#include <gtest/gtest.h>
#include <EWebKit.h>
#include <EFLTestLauncher.h>
#include <Ecore.h>

#define LOCAL_STORAGE_DATA_BASE_PATH "/tmp"
#define KEY_TEST_NAME "key_test"
#define VALUE_TEST "value_test"
static Ecore_Timer *timer = NULL;

using namespace EFLUnitTests;

/**
 * Checks adding a new value to the local storage with read only attrubute.
 */
void onEwkLocalStorageItemAddTest(void* data, Evas_Object* webView, void* event_info)
{
    unsigned size_before_add, size_after_add, read_only, err;
    Eina_Bool item_add_result, data_base_path_result;
    char* added_item_value;

    read_only = 1;
    size_before_add = size_after_add = err = 0;
    item_add_result = data_base_path_result = EINA_FALSE;
    added_item_value = NULL;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    ewk_frame_local_storage_clear(ewk_view_frame_main_get(webView), 1);
    size_before_add = ewk_frame_local_storage_size(ewk_view_frame_main_get(webView));
    EXPECT_EQ(true, size_before_add == 0);
    item_add_result = ewk_frame_local_storage_item_set(ewk_view_frame_main_get(webView), KEY_TEST_NAME, VALUE_TEST, &err, read_only);
    EXPECT_EQ(true, item_add_result);
    added_item_value = ewk_frame_local_storage_item_get(ewk_view_frame_main_get(webView), KEY_TEST_NAME);
    EXPECT_STREQ(VALUE_TEST, added_item_value);
    size_after_add = ewk_frame_local_storage_size(ewk_view_frame_main_get(webView));
    EXPECT_EQ(true, size_after_add);

    END_TEST();
}
/**
 * Tests removing the item from the local storage.
 * If the read only attribute was set the item shouldn't be removed.
 */
void onEwkLocalStorageItemRemoveTest(void* data, Evas_Object* webView, void* event_info)
{
    unsigned err = 0;
    Eina_Bool rem_item_result, data_base_path_result;
    rem_item_result = data_base_path_result = EINA_FALSE;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    // checks if item is saved to the data base
    char* item_value = ewk_frame_local_storage_item_get(ewk_view_frame_main_get(webView), KEY_TEST_NAME);
    EXPECT_STREQ(VALUE_TEST, item_value);
    rem_item_result = ewk_frame_local_storage_item_remove(ewk_view_frame_main_get(webView), KEY_TEST_NAME, &err);
    EXPECT_EQ(false, rem_item_result);

    free(item_value);
    END_TEST();
}

/**
 * Tests clearing the items from the local storage without read only attribute.
 * If any item was set with the read only attribute the item shouldn't be removed.
 */
void onEwkLocalStorageItemsClearTest(void* data, Evas_Object* webView, void* event_info)
{
    unsigned err = 0;
    int clear_read_only_items = 0; // doesn't clear items with the read only attributes
    char *item_value = NULL;
    Eina_Bool data_base_path_result = EINA_FALSE;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    Eina_Bool clear_items_result = ewk_frame_local_storage_clear(ewk_view_frame_main_get(webView), clear_read_only_items);
    EXPECT_EQ(true, clear_items_result);
    // we've set for an item(KEY_TEST_NAME, VALUE_TEST) the read only flag and the item should exist after clear
    item_value = ewk_frame_local_storage_item_get(ewk_view_frame_main_get(webView), KEY_TEST_NAME);
    ASSERT_STREQ(VALUE_TEST, item_value);
    free(item_value);
    END_TEST();
}

Eina_Bool verify_cleared_data(void *data)
{
    if (timer) {
        ecore_timer_del(timer);
        timer = NULL;
    }
    END_TEST();
    return EINA_TRUE;
}

/**
 * Tests clearing the all items from the local storage.
 */
void onEwkLocalStorageAllItemsClearTest(void* data, Evas_Object* webView, void* event_info)
{
    int clear_read_only_items = 1; // it clears the items with the read only attributes too
    Eina_Bool clear_items_result, data_base_path_result;
    clear_items_result = data_base_path_result = EINA_FALSE;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    clear_items_result = ewk_frame_local_storage_clear(ewk_view_frame_main_get(webView), clear_read_only_items);
    timer = ecore_timer_add(2, verify_cleared_data, NULL);
    EXPECT_EQ(true, data_base_path_result && clear_items_result);
    END_TEST();
}

/**
 * Checks size of data base after clearing. It should be 0.
 */
void onEwkLocalStorageSizeTest(void* data, Evas_Object* webView, void* event_info)
{
    Eina_Bool data_base_path_result = EINA_FALSE;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    EXPECT_EQ(true, data_base_path_result && ewk_frame_local_storage_size(ewk_view_frame_main_get(webView)) == 0);
}

/**
 * If the item doesn't exist method ewk_frame_local_storage_item_get should return 0.
 */
void onEwkLocalStorageItemExistsTest(void* data, Evas_Object* webView, void* event_info) {

    Eina_Bool data_base_path_result = EINA_FALSE;

    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    EXPECT_EQ(true, data_base_path_result && ewk_frame_local_storage_item_get(ewk_view_frame_main_get(webView), KEY_TEST_NAME) == 0);
    END_TEST();
}
/**
 * Test if it returns empty value for provided key
 */
void onEwkLocalStorageEmptyItemGetTest(void* data, Evas_Object* webView, void* event_info)
{
    Eina_Bool data_base_path_result = EINA_FALSE;
    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    ewk_frame_local_storage_clear(ewk_view_frame_main_get(webView), 1);
    unsigned err = 0;
    unsigned read_only = 1;
    Eina_Bool item_add_result = ewk_frame_local_storage_item_set(ewk_view_frame_main_get(webView), KEY_TEST_NAME, "", &err, read_only);
    char* value_item = ewk_frame_local_storage_item_get(ewk_view_frame_main_get(webView), KEY_TEST_NAME);
    EXPECT_EQ(true, strlen(value_item) == 0);
    free(value_item);
    END_TEST();
}
/**
 * Test if it returns empty key for provided index
 */
void onEwkLocalStorageEmptyKeyGetTest(void* data, Evas_Object* webView, void* event_info)
{
    Eina_Bool data_base_path_result = EINA_FALSE;
    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    Eina_Bool clear = ewk_frame_local_storage_clear(ewk_view_frame_main_get(webView), 1);
    ASSERT_EQ(true, clear);

    unsigned err = 0;
    unsigned read_only = 1;
    Eina_Bool item_add_result = ewk_frame_local_storage_item_set(ewk_view_frame_main_get(webView), "", "", &err, read_only);
    char* key_item = ewk_frame_local_storage_key_get(ewk_view_frame_main_get(webView), 0);
    EXPECT_EQ(true, strlen(key_item) == 0);
    free(key_item);
    END_TEST();
}
/**
 * Tests if returns null key for incorrect index
 */
void onEwkLocalStorageEmptyKeyIfNullGetTetst(void* data, Evas_Object* webView, void* event_info)
{
    Eina_Bool data_base_path_result = EINA_FALSE;
    if (!(data_base_path_result = ewk_view_setting_local_storage_database_path_set(webView, LOCAL_STORAGE_DATA_BASE_PATH)))
        LOG_ERROR("Can not set the local storage database path.");

    unsigned err = 0;
    unsigned read_only = 1;
    Eina_Bool item_add_result = ewk_frame_local_storage_item_set(ewk_view_frame_main_get(webView), "", "", &err, read_only);
    char* key_item = ewk_frame_local_storage_key_get(ewk_view_frame_main_get(webView), 2);
    EXPECT_EQ(true, !key_item);
    END_TEST();

}

TEST(EwkLocalStorageTests, onEwkLocalStorageItemAddTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageItemAddTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageItemRemoveTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageItemRemoveTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageItemsClearTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageItemsClearTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageAllItemsClearTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageAllItemsClearTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageSizeTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageSizeTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageItemExistsTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageItemExistsTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageEmptyItemGetTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageEmptyItemGetTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageEmptyKeyGetTest)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageEmptyKeyGetTest, "load,finished", NULL);
}

TEST(EwkLocalStorageTests, onEwkLocalStorageEmptyKeyIfNullGetTetst)
{
    RUN_TEST("http://www.webkit.org", onEwkLocalStorageEmptyKeyIfNullGetTetst, "load,finished", NULL);
}
