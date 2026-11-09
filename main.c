void run_complex_tests(void);
void run_vector_tests(void);
void run_matrix_tests(void);
void run_wave_tests(void);
void run_simulation_tests(void);
void test_wave_extra_coverage(void);
void test_simulation_extra_coverage(void);
void test_allocation_failures(void);
void test_simulation_nonfinite_intensity(void);
void test_simulation_dimension_overflow(void);

int main(void) {
    run_complex_tests();
    run_vector_tests();
    run_matrix_tests();
    run_wave_tests();
    run_simulation_tests();
    test_allocation_failures();
    test_simulation_nonfinite_intensity();
    test_simulation_dimension_overflow();
    return 0;
}