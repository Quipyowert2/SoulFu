#include <check.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Minimal stubs / globals used by dcodeddd.c.
   These stubs are intentionally small and test-only. Expand as needed. */
unsigned char mainbuffer[65536];
unsigned char subbuffer[65536];
unsigned char thirdbuffer[65536];
unsigned char fourthbuffer[65536];

/* very small fake sdf_index, one entry */
unsigned char fake_index[16*1] = {0};
unsigned char *sdf_index = fake_index;
int sdf_num_files = 1;
int sdf_extra_files = 1;

#define X 0
#define Y 0
#define Z 0

// Copied from common.c
//-----------------------------------------------------------------------------------------------
void cross_product(float* A_xyz, float* B_xyz, float* C_xyz)
{
    // <ZZ> This function crosses two vectors, A and B, and gives the result in C.  C should be
    //      a different location than either A or B...
    C_xyz[X] = (A_xyz[Y]*B_xyz[Z]) - (A_xyz[Z]*B_xyz[Y]);
    C_xyz[Y] = (A_xyz[Z]*B_xyz[X]) - (A_xyz[X]*B_xyz[Z]);
    C_xyz[Z] = (A_xyz[X]*B_xyz[Y]) - (A_xyz[Y]*B_xyz[X]);
// !!!BAD!!!
// !!!BAD!!!  Should macroize...
// !!!BAD!!!
}

//-----------------------------------------------------------------------------------------------
float vector_length(float* A_xyz)
{
    // <ZZ> This function returns the length of a vector.
    return ((float) sqrt(A_xyz[X]*A_xyz[X] + A_xyz[Y]*A_xyz[Y] + A_xyz[Z]*A_xyz[Z]));
// !!!BAD!!!
// !!!BAD!!!  Should macroize...
// !!!BAD!!!
}

// End of common.c functions

/* Helpers used by dcodeddd.c (signatures match what's expected there) */
unsigned int sdf_read_unsigned_int(unsigned char *p) {
    uint32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}
unsigned short sdf_read_unsigned_short(unsigned char *p) {
    uint16_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}
unsigned char *sdf_find_filetype(const char *name, int t) { return NULL; }
unsigned char *sdf_get_new_index(void) { return fake_index; }
void sdf_write_unsigned_int(unsigned char *p, unsigned int v) { memcpy(p, &v, sizeof(v)); }

// stub
unsigned char render_pregenerate_normals(unsigned char* data, unsigned short frame, unsigned char detail_level) { return 0; }

signed char sdf_get_filename(int num, char* filename, unsigned char* filetype) { return 0; }

/* minimal log_message so linking succeeds */
void log_message(const char *fmt, ...) { }

/* declare the function under test (from dcodeddd.c) */
signed char decode_ddd(unsigned char* index, unsigned char* filename);

/* Build a tiny fake DDD in a heap buffer and point the fake_index to it.
   This constructs a very small header so decode_ddd can parse the header
   and then will either proceed or hit other code paths you can stub later. */
static unsigned char *build_minimal_ddd(unsigned int *out_size) {
    unsigned char *buf = malloc(4096);
    memset(buf, 0, 4096);
    /* Write a simple header:
       2 bytes scale, 2 bytes flags, 1 byte ?, 1 byte DETAIL_LEVEL_MAX,
       1 byte num_base_model, 2 bytes num_bone_frame...
       Keep other data minimal or zero so code paths that expect more data see zeros.
    */
    uint16_t scale = 256; /* example */
    uint16_t flags = 0;
    uint8_t unused = 0;
    uint8_t detail_levels = 1;
    uint8_t num_base_model = 0;
    uint16_t num_bone_frame = 0;

    unsigned char *p = buf;
    memcpy(p, &scale, 2); p += 2;
    memcpy(p, &flags, 2); p += 2;
    *p = unused; p++;
    *p = detail_levels; p++;
    *p = num_base_model; p++;
    memcpy(p, &num_bone_frame, 2); p += 2;

    *out_size = 4096;
    return buf;
}

START_TEST(test_decode_ddd_smoke)
{
    unsigned int ddd_size;
    unsigned char *ddd = build_minimal_ddd(&ddd_size);

    /* write pointer into fake_index as a 32-bit value (old code uses 32-bit offsets) */
    uint32_t ptr32 = (uint32_t)(uintptr_t)ddd;
    memcpy(fake_index, &ptr32, sizeof(ptr32));
    /* size in index+4 uses 24-bit size field in original code; set some small size */
    uint32_t size_val = ddd_size & 0x00FFFFFF;
    memcpy(fake_index + 4, &size_val, sizeof(size_val));

    /* call decode_ddd; the test asserts it returns TRUE (1) or at least does not crash.
       You may need to extend stubs if decode_ddd tries to allocate or write into other
       sdf structures. */
    signed char ok = decode_ddd(fake_index, (unsigned char*)"test");
    /* We don't assert success yet; we're mainly guarding against crashes.
       But assert it returns 0/1 to observe behavior. */
    ck_assert_msg(ok == 1 || ok == 0, "decode_ddd returned unexpected value");
    free(ddd);
}
END_TEST

Suite *ddd_suite(void) {
    Suite *s = suite_create("ddd");
    TCase *tc_core = tcase_create("core");
    tcase_add_test(tc_core, test_decode_ddd_smoke);
    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed;
    Suite *s = ddd_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}