void run_complex_tests(void);
void run_vector_tests(void);
void run_matrix_tests(void);
void run_wave_tests(void);

int main(void) {
    run_complex_tests();
    run_vector_tests();
    run_matrix_tests();
    run_wave_tests();
    return 0;
}