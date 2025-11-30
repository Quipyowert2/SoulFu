#define MAINBUFFERSIZE (32*MEG)         // 16 Meg for temporary buffers, 4 Meg for map, 12 Meg for room...

extern unsigned char* mainbuffer;       // A General purpose buffer
extern unsigned char* subbuffer;        // A subset of the mainbuffer
extern unsigned char* thirdbuffer;      // A subset of the mainbuffer
extern unsigned char* fourthbuffer;     // A subset of the mainbuffer
extern unsigned char* mapbuffer;        // A subset of the mainbuffer
extern unsigned char* roombuffer;

#define NUM_SINE_ENTRIES  4096
extern float sine_table[NUM_SINE_ENTRIES];

extern float cosine_table[NUM_SINE_ENTRIES];

//-----------------------------------------------------------------------------------------------
void sine_table_setup();

//-----------------------------------------------------------------------------------------------
extern unsigned int timer_start_time;

extern unsigned int timer_end_time;

extern unsigned int timer_end_length;

void timer_start();

//-----------------------------------------------------------------------------------------------
void timer_end();

//-----------------------------------------------------------------------------------------------
extern unsigned int main_timer_length;

extern unsigned int main_timer_start_time;

void main_timer_start();

//-----------------------------------------------------------------------------------------------
extern unsigned int main_timer_end_time;

extern float main_timer_fps;

void main_timer_end();

//-----------------------------------------------------------------------------------------------
void make_uppercase(char *string);

//-----------------------------------------------------------------------------------------------
void free_mainbuffer(void);

//-----------------------------------------------------------------------------------------------
signed char get_mainbuffer(void);

//-----------------------------------------------------------------------------------------------
int count_indentation(char *string);

//-----------------------------------------------------------------------------------------------
void datadump(unsigned char* location, int size, signed char append);

//-----------------------------------------------------------------------------------------------
void cross_product(float* A_xyz, float* B_xyz, float* C_xyz);

#define dot_product(A, B) (A[X]*B[X] + A[Y]*B[Y] + A[Z]*B[Z])

//-----------------------------------------------------------------------------------------------
float vector_length(float* A_xyz);

// This macro swaps the bytes in an unsigned int...  Converts between endian formats...
#define swap_32_bit_endian(A) { A = (A<<24) | ((A&0xFF00)<<8) | ((A>>8)&0xFF00) | (A>>24); }

// This macro does the same thing, but with a [4] array of unsigned chars...
extern unsigned char global_endian_swap;
#define swap_32_bit_endian_array(A) { global_endian_swap = A[0];  A[0] = A[3];  A[3] = global_endian_swap;  global_endian_swap = A[1];  A[1] = A[2];  A[2] = global_endian_swap; }
