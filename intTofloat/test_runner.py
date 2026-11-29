
import subprocess
from pathlib import Path

# Replace this with your actual executable path!
# To view the executable path, you can go to Build > Rebuild Solution in Visual Studio, 
# and then check the output window for the path to the generated executable.
# Once done, run test_runner.py in the root directory of the project to execute the tests.

# EXE = Path("x64/Debug/lbyarchtest.exe")
# ash testing
EXE = Path("C:/Users/pa_as/Documents/GitHub/T12627-LBYARCH/x64/Debug/intTofloat.exe")
TEST_DIR = Path("tests")
EXPECTED_DIR = TEST_DIR / "expected"

def normalize(text):
    # Ignore differences in spaces and line breaks.
    return " ".join(text.split())

def run_tests():
    test_files = sorted(TEST_DIR.glob("TC*.txt"))

    passed = 0
    failed = 0

    print("========== IMAGE CONVERSION TESTS ==========\n")

    for test_file in test_files:
        expected_file = EXPECTED_DIR / test_file.name

        if not expected_file.exists():
            print(f"[SKIP] {test_file.name} - Missing expected output")
            continue

        try:
            input_text = test_file.read_text()
            expected_output = expected_file.read_text()

            result = subprocess.run(
                [str(EXE.resolve())],
                input=input_text,
                capture_output=True,
                text=True,
                timeout=10
            )

            if result.returncode != 0:
                print(f"[FAIL] {test_file.name} - Program exited with an error")
                failed += 1
                continue

            if normalize(result.stdout) == normalize(expected_output):
                print(f"[PASS] {test_file.name}")
                passed += 1
            else:
                print(f"[FAIL] {test_file.name} - Output mismatch")
                failed += 1

        except subprocess.TimeoutExpired:
            print(f"[FAIL] {test_file.name} - Execution timed out")
            failed += 1
        except Exception as e:
            print(f"[ERROR] {test_file.name} - {e}")
            failed += 1

    print("\n=============== TEST SUMMARY ===============")
    print(f"Passed: {passed}")
    print(f"Failed: {failed}")
    print(f"Total:  {passed + failed}")
    print("============================================")

if __name__ == "__main__":
    run_tests()
