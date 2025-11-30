#include <check.h>
#include <stdlib.h>

START_TEST(test_truth) {
    ck_assert_int_eq(1 + 1, 2);
}
END_TEST

Suite *basic_suite(void) {
    Suite *s = suite_create("basic");
    TCase *tc_core = tcase_create("core");
    tcase_add_test(tc_core, test_truth);
    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed;
    Suite *s = basic_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}