// ======================================================
// PROGRAM PENENTU GRADE NILAI (A, B, C, D, E)
// Teknik Pengujian: BVA dan STT
// Bahasa: C++
// ======================================================

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

// ======================================================
// STRUCT UNTUK MENYIMPAN HISTORY STATE
// ======================================================
struct StateRecord {
    string fromState;
    string toState;
    int nilai;
    string grade;
    
    StateRecord(string from, string to, int n = -1, string g = "") 
        : fromState(from), toState(to), nilai(n), grade(g) {}
};

// ======================================================
// CLASS PENENTU GRADE
// ======================================================
class PenentuGrade {
private:
    string state;
    int nilai;
    string grade;
    vector<StateRecord> history;
    
    void recordState(string newState) {
        // Catat transisi state
        StateRecord record(state, newState, nilai, grade);
        history.push_back(record);
        state = newState;
    }
    
public:
    PenentuGrade() {
        state = "START";
        nilai = -1;
        grade = "";
        history.clear();
    }
    
    string tentukanGrade(string input) {
        // Catat transisi ke validasi
        recordState("VALIDASI_NILAI");
        
        // Validasi tipe data (apakah input berupa angka)
        int nilai_int = 0;
        bool isNumber = true;
        
        if (input.empty()) {
            isNumber = false;
        } else {
            for (char c : input) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }
        }
        
        if (!isNumber) {
            recordState("ERROR_INPUT");
            return "ERROR: Input harus berupa angka!";
        }
        
        // Konversi ke integer
        nilai_int = stoi(input);
        
        // Validasi range
        if (nilai_int < 0 || nilai_int > 100) {
            recordState("ERROR_RANGE");
            return "ERROR: Nilai " + to_string(nilai_int) + " di luar range (0-100)!";
        }
        
        // Penentuan grade
        recordState("PROSES_GRADE");
        
        string grade_str;
        string keterangan;
        
        if (nilai_int >= 85) {
            grade_str = "A";
            keterangan = "Sangat Baik";
        } else if (nilai_int >= 70) {
            grade_str = "B";
            keterangan = "Baik";
        } else if (nilai_int >= 60) {
            grade_str = "C";
            keterangan = "Cukup";
        } else if (nilai_int >= 50) {
            grade_str = "D";
            keterangan = "Kurang";
        } else {
            grade_str = "E";
            keterangan = "Sangat Kurang";
        }
        
        this->nilai = nilai_int;
        this->grade = grade_str;
        recordState("OUTPUT_GRADE");
        
        return "Grade: " + grade_str + " (" + keterangan + ")";
    }
    
    void reset() {
        recordState("RESET");
        recordState("START");
        nilai = -1;
        grade = "";
    }
    
    string getState() {
        return state;
    }
    
    void printHistory() {
        cout << "\n" << string(70, '=') << endl;
        cout << "RIWAYAT STATE TRANSITION (STATE TRANSITION TESTING)" << endl;
        cout << string(70, '=') << endl;
        cout << left << setw(4) << "No" << " | " 
             << setw(15) << "From State" << " | " 
             << setw(15) << "To State" << " | " 
             << setw(6) << "Nilai" << " | " 
             << setw(6) << "Grade" << endl;
        cout << string(70, '-') << endl;
        
        for (size_t i = 1; i < history.size(); i++) {
            string nilaiStr = (history[i].nilai == -1) ? "-" : to_string(history[i].nilai);
            string gradeStr = history[i].grade.empty() ? "-" : history[i].grade;
            
            cout << left << setw(4) << i << " | " 
                 << setw(15) << history[i].fromState << " | " 
                 << setw(15) << history[i].toState << " | " 
                 << setw(6) << nilaiStr << " | " 
                 << setw(6) << gradeStr << endl;
        }
        cout << string(70, '=') << endl;
    }
};

// ======================================================
// PENGUJIAN BOUNDARY VALUE ANALYSIS (BVA)
// ======================================================
void runBVATest() {
    cout << "\n" << string(70, '=') << endl;
    cout << "PENGUJIAN BVA - BOUNDARY VALUE ANALYSIS" << endl;
    cout << "Program Penentu Grade Nilai (A, B, C, D, E)" << endl;
    cout << string(70, '=') << endl;
    
    // Struktur untuk test case
    struct TestCase {
        int nilai;
        string expected;
        string desc;
    };
    
    vector<TestCase> testCases = {
        // Batas error bawah
        {-1, "ERROR", "Batas bawah -1 (di bawah minimum)"},
        
        // Batas grade E (0-49)
        {0, "Grade: E", "Batas bawah E"},
        {1, "Grade: E", "Satu di atas batas bawah E"},
        {48, "Grade: E", "Satu di bawah batas atas E"},
        {49, "Grade: E", "Batas atas E"},
        
        // Batas grade D (50-59)
        {50, "Grade: D", "Batas bawah D"},
        {51, "Grade: D", "Satu di atas batas bawah D"},
        {58, "Grade: D", "Satu di bawah batas atas D"},
        {59, "Grade: D", "Batas atas D"},
        
        // Batas grade C (60-69)
        {60, "Grade: C", "Batas bawah C"},
        {61, "Grade: C", "Satu di atas batas bawah C"},
        {68, "Grade: C", "Satu di bawah batas atas C"},
        {69, "Grade: C", "Batas atas C"},
        
        // Batas grade B (70-84)
        {70, "Grade: B", "Batas bawah B"},
        {71, "Grade: B", "Satu di atas batas bawah B"},
        {83, "Grade: B", "Satu di bawah batas atas B"},
        {84, "Grade: B", "Batas atas B"},
        
        // Batas grade A (85-100)
        {85, "Grade: A", "Batas bawah A"},
        {86, "Grade: A", "Satu di atas batas bawah A"},
        {99, "Grade: A", "Satu di bawah batas atas A"},
        {100, "Grade: A", "Batas atas A"},
        
        // Batas error atas
        {101, "ERROR", "Batas atas 101 (di atas maksimum)"}
    };
    
    cout << "\n" << left 
         << setw(5) << "No" 
         << " | " << setw(10) << "Input"
         << " | " << setw(25) << "Keterangan Batas"
         << " | " << setw(20) << "Output"
         << " | " << setw(8) << "Status" << endl;
    cout << string(70, '-') << endl;
    
    int passCount = 0;
    
    for (size_t i = 0; i < testCases.size(); i++) {
        PenentuGrade program;
        string output = program.tentukanGrade(to_string(testCases[i].nilai));
        
        // Cek apakah output sesuai
        bool isPass = (output.find(testCases[i].expected) != string::npos);
        if (isPass) passCount++;
        
        string status = isPass ? "✓ PASS" : "✗ FAIL";
        
        // Truncate output jika terlalu panjang
        string outputShort = output.substr(0, 19);
        
        cout << left 
             << setw(5) << i+1 
             << " | " << setw(10) << testCases[i].nilai
             << " | " << setw(25) << testCases[i].desc
             << " | " << setw(20) << outputShort
             << " | " << setw(8) << status << endl;
    }
    
    cout << string(70, '-') << endl;
    cout << "\nTotal Test Case: " << testCases.size() << endl;
    cout << "PASS: " << passCount << endl;
    cout << "FAIL: " << testCases.size() - passCount << endl;
    cout << "Persentase Keberhasilan: " << (passCount * 100 / testCases.size()) << "%" << endl;
}

// ======================================================
// PENGUJIAN STATE TRANSITION TESTING (STT)
// ======================================================
void runSTTTest() {
    cout << "\n" << string(70, '=') << endl;
    cout << "PENGUJIAN STT - STATE TRANSITION TESTING" << endl;
    cout << "Program Penentu Grade Nilai (A, B, C, D, E)" << endl;
    cout << string(70, '=') << endl;
    
    // Struct untuk skenario
    struct Skenario {
        string name;
        vector<string> inputs;
        vector<string> expectedStates;
        string expectedOutput;
    };
    
    vector<Skenario> skenario = {
        {"TC-STT-01: Skenario Normal (Nilai Valid - Grade A)", {"95"}, 
         {"START", "VALIDASI_NILAI", "PROSES_GRADE", "OUTPUT_GRADE"}, "Grade: A"},
        {"TC-STT-02: Skenario Normal (Nilai Valid - Grade B)", {"75"}, 
         {"START", "VALIDASI_NILAI", "PROSES_GRADE", "OUTPUT_GRADE"}, "Grade: B"},
        {"TC-STT-03: Skenario Normal (Nilai Valid - Grade C)", {"65"}, 
         {"START", "VALIDASI_NILAI", "PROSES_GRADE", "OUTPUT_GRADE"}, "Grade: C"},
        {"TC-STT-04: Skenario Normal (Nilai Valid - Grade D)", {"55"}, 
         {"START", "VALIDASI_NILAI", "PROSES_GRADE", "OUTPUT_GRADE"}, "Grade: D"},
        {"TC-STT-05: Skenario Normal (Nilai Valid - Grade E)", {"30"}, 
         {"START", "VALIDASI_NILAI", "PROSES_GRADE", "OUTPUT_GRADE"}, "Grade: E"},
        {"TC-STT-06: Skenario Error (Input Bukan Angka)", {"abc"}, 
         {"START", "VALIDASI_NILAI", "ERROR_INPUT"}, "ERROR"},
        {"TC-STT-07: Skenario Error (Nilai di Bawah 0)", {"-5"}, 
         {"START", "VALIDASI_NILAI", "ERROR_RANGE"}, "ERROR"},
        {"TC-STT-08: Skenario Error (Nilai di Atas 100)", {"150"}, 
         {"START", "VALIDASI_NILAI", "ERROR_RANGE"}, "ERROR"}
    };
    
    for (size_t s = 0; s < skenario.size(); s++) {
        cout << "\n>>> " << skenario[s].name << endl;
        cout << string(50, '-') << endl;
        
        PenentuGrade program;
        
        for (size_t i = 0; i < skenario[s].inputs.size(); i++) {
            string output = program.tentukanGrade(skenario[s].inputs[i]);
            cout << "Input: " << skenario[s].inputs[i] << endl;
            cout << "Output: " << output << endl;
        }
        
        program.printHistory();
        
        // Verifikasi state akhir
        string finalState = program.getState();
        string expectedFinal = skenario[s].expectedStates.back();
        
        bool isPass = (finalState == expectedFinal);
        
        if (isPass) {
            cout << "\n✓ STATUS: PASS - State akhir '" << finalState << "' sesuai yang diharapkan" << endl;
        } else {
            cout << "\n✗ STATUS: FAIL - State akhir '" << finalState << "' tidak sesuai (diharapkan '" << expectedFinal << "')" << endl;
        }
        
        cout << "\nTekan Enter untuk melanjutkan ke skenario berikutnya...";
        cin.ignore();
        cin.get();
    }
}

// ======================================================
// PROGRAM UTAMA (MAIN MENU)
// ======================================================
int main() {
    int pilihan;
    
    while (true) {
        cout << "\n" << string(70, '=') << endl;
        cout << "PROGRAM PENENTU GRADE NILAI (A, B, C, D, E)" << endl;
        cout << string(70, '=') << endl;
        cout << "1. Input Nilai (Mode Interaktif)" << endl;
        cout << "2. Jalankan Pengujian BVA (Boundary Value Analysis)" << endl;
        cout << "3. Jalankan Pengujian STT (State Transition Testing)" << endl;
        cout << "4. Keluar" << endl;
        cout << string(70, '=') << endl;
        cout << "\nPilihan Anda (1-4): ";
        cin >> pilihan;
        
        if (pilihan == 1) {
            PenentuGrade program;
            string nilai;
            cout << "Masukkan nilai (0-100): ";
            cin >> nilai;
            cout << "\n" << program.tentukanGrade(nilai) << endl;
            program.printHistory();
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            
        } else if (pilihan == 2) {
            runBVATest();
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
            
        } else if (pilihan == 3) {
            runSTTTest();
            
        } else if (pilihan == 4) {
            cout << "\nTerima kasih telah menggunakan program ini!" << endl;
            break;
            
        } else {
            cout << "\nPilihan tidak valid! Silakan pilih 1-4." << endl;
        }
    }
    
    return 0;
}