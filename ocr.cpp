#include <Windows.h>
#include <cassert>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <filesystem>

#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

// DLL image structure
struct OcrImage {
    __int32 type;
    __int32 cols;
    __int32 rows;
    __int32 _unk;
    __int64 step;
    __int64 data_ptr;
};

// Bounding box (4 points, 8 floats)
struct BBox {
    float points[8];
};

class OneOcrEngine {
public:
    typedef __int64(__cdecl *CreateOcrInitOptions_t)(__int64 *);
    typedef __int64(__cdecl *GetOcrLineCount_t)(__int64, __int64 *);
    typedef __int64(__cdecl *GetOcrLine_t)(__int64, __int64, __int64 *);
    typedef __int64(__cdecl *GetOcrLineContent_t)(__int64, __int64 *);
    typedef __int64(__cdecl *GetOcrLineBoundingBox_t)(__int64, __int64 *);
    typedef __int64(__cdecl *GetOcrLineWordCount_t)(__int64, __int64 *);
    typedef __int64(__cdecl *GetOcrWord_t)(__int64, __int64, __int64 *);
    typedef __int64(__cdecl *GetOcrWordContent_t)(__int64, __int64 *);
    typedef __int64(__cdecl *GetOcrWordBoundingBox_t)(__int64, __int64 *);
    typedef __int64(__cdecl *OcrProcessOptionsSetMaxRecognitionLineCount_t)(__int64, __int64);
    typedef __int64(__cdecl *RunOcrPipeline_t)(__int64, OcrImage *, __int64, __int64 *);
    typedef __int64(__cdecl *CreateOcrProcessOptions_t)(__int64 *);
    typedef __int64(__cdecl *OcrInitOptionsSetUseModelDelayLoad_t)(__int64, char);
    typedef __int64(__cdecl *CreateOcrPipeline_t)(__int64, __int64, __int64, __int64 *);

    OneOcrEngine(const std::string& dllPath = "oneocr.dll");
    ~OneOcrEngine();

    void Process(const Mat& img);

private:
    HINSTANCE m_hDLL;

    CreateOcrInitOptions_t CreateOcrInitOptions;
    GetOcrLineCount_t GetOcrLineCount;
    GetOcrLine_t GetOcrLine;
    GetOcrLineContent_t GetOcrLineContent;
    GetOcrLineBoundingBox_t GetOcrLineBoundingBox;
    GetOcrLineWordCount_t GetOcrLineWordCount;
    GetOcrWord_t GetOcrWord;
    GetOcrWordContent_t GetOcrWordContent;
    GetOcrWordBoundingBox_t GetOcrWordBoundingBox;
    OcrProcessOptionsSetMaxRecognitionLineCount_t OcrProcessOptionsSetMaxRecognitionLineCount;
    RunOcrPipeline_t RunOcrPipeline;
    CreateOcrProcessOptions_t CreateOcrProcessOptions;
    OcrInitOptionsSetUseModelDelayLoad_t OcrInitOptionsSetUseModelDelayLoad;
    CreateOcrPipeline_t CreateOcrPipeline;

    void loadFunctions();
    std::string getExeDir();
};

std::string OneOcrEngine::getExeDir() {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    std::string strPath = path;
    size_t lastSlash = strPath.find_last_of("\\/");
    return (lastSlash == std::string::npos) ? "." : strPath.substr(0, lastSlash);
}

OneOcrEngine::OneOcrEngine(const std::string& dllPath) {
    m_hDLL = LoadLibraryA(dllPath.c_str());
    if (!m_hDLL) {
        throw std::runtime_error("Failed to load " + dllPath + ".\n"
            "Make sure oneocr.dll, oneocr.onemodel, and onnxruntime.dll are in the same folder as this program.\n"
            "Refer to GUIDE.md for instructions on how to obtain these files.\n"
            "Error code: " + std::to_string(GetLastError()));
    }
    loadFunctions();
}

OneOcrEngine::~OneOcrEngine() {
    if (m_hDLL) {
        FreeLibrary(m_hDLL);
    }
}

#define LOAD_FUNC(name) \
    name = (name##_t)GetProcAddress(m_hDLL, #name); \
    if (!name) throw std::runtime_error("Failed to get address for " #name);

void OneOcrEngine::loadFunctions() {
    LOAD_FUNC(CreateOcrInitOptions);
    LOAD_FUNC(GetOcrLineCount);
    LOAD_FUNC(GetOcrLine);
    LOAD_FUNC(GetOcrLineContent);
    LOAD_FUNC(GetOcrLineBoundingBox);
    LOAD_FUNC(GetOcrLineWordCount);
    LOAD_FUNC(GetOcrWord);
    LOAD_FUNC(GetOcrWordContent);
    LOAD_FUNC(GetOcrWordBoundingBox);
    LOAD_FUNC(OcrProcessOptionsSetMaxRecognitionLineCount);
    LOAD_FUNC(RunOcrPipeline);
    LOAD_FUNC(CreateOcrProcessOptions);
    LOAD_FUNC(OcrInitOptionsSetUseModelDelayLoad);
    LOAD_FUNC(CreateOcrPipeline);
}

void OneOcrEngine::Process(const Mat& img) {
    Mat img_rgba;
    if (img.channels() == 3) {
        cvtColor(img, img_rgba, COLOR_BGR2BGRA);
    } else if (img.channels() == 4) {
        img_rgba = img;
    } else {
        throw std::runtime_error("Unsupported image type (must be 3 or 4 channels)");
    }

    OcrImage ig = {
        .type = 3,
        .cols = img_rgba.cols,
        .rows = img_rgba.rows,
        ._unk = 0,
        .step = (__int64)img_rgba.step,
        .data_ptr = (__int64)img_rgba.data
    };

    __int64 ctx = 0;
    __int64 pipeline = 0;
    __int64 opt = 0;
    __int64 instance = 0;

    if (CreateOcrInitOptions(&ctx) != 0) throw std::runtime_error("CreateOcrInitOptions failed");

    // Ensure ctx is freed? No obvious free function, but we should be careful.

    if (OcrInitOptionsSetUseModelDelayLoad(ctx, 0) != 0) throw std::runtime_error("OcrInitOptionsSetUseModelDelayLoad failed");

    const char *key = "kj)TGtrK>f]b[Piow.gU+nC@s\"\"\"\"\"\"4";

    // Try to find the model file in the executable directory first
    std::string modelPath = getExeDir() + "\\oneocr.onemodel";
    if (!std::filesystem::exists(modelPath)) {
        modelPath = "oneocr.onemodel";
    }

    if (CreateOcrPipeline((__int64)modelPath.c_str(), (__int64)key, ctx, &pipeline) != 0) {
        throw std::runtime_error("CreateOcrPipeline failed.\n"
            "This usually means 'oneocr.onemodel' is missing or the decryption key is invalid.\n"
            "Ensure 'oneocr.onemodel' is in the same folder as the executable or in the current directory.");
    }

    cout << "OCR model loaded..." << endl;

    if (CreateOcrProcessOptions(&opt) != 0) throw std::runtime_error("CreateOcrProcessOptions failed");
    if (OcrProcessOptionsSetMaxRecognitionLineCount(opt, 1000) != 0) throw std::runtime_error("OcrProcessOptionsSetMaxRecognitionLineCount failed");

    if (RunOcrPipeline(pipeline, &ig, opt, &instance) != 0) throw std::runtime_error("RunOcrPipeline failed");

    cout << "Running OCR pipeline..." << endl;

    __int64 lc = 0;
    if (GetOcrLineCount(instance, &lc) != 0) throw std::runtime_error("GetOcrLineCount failed");

    cout << "Recognized " << lc << " lines" << endl;

    for (__int64 i = 0; i < lc; i++) {
        __int64 line = 0;
        GetOcrLine(instance, i, &line);
        if (!line) continue;

        __int64 line_content_ptr = 0;
        GetOcrLineContent(line, &line_content_ptr);
        const char* text = reinterpret_cast<const char*>(line_content_ptr);

        __int64 bbox_ptr = 0;
        GetOcrLineBoundingBox(line, &bbox_ptr);
        float* bbox = reinterpret_cast<float*>(bbox_ptr);

        printf("%02lld: %s\n", i, text);
        if (bbox) {
            printf("    BBox: (%.1f, %.1f), (%.1f, %.1f), (%.1f, %.1f), (%.1f, %.1f)\n",
                bbox[0], bbox[1], bbox[2], bbox[3], bbox[4], bbox[5], bbox[6], bbox[7]);
        }

        __int64 wc = 0;
        GetOcrLineWordCount(line, &wc);
        for (__int64 j = 0; j < wc; j++) {
            __int64 word = 0;
            GetOcrWord(line, j, &word);
            if (!word) continue;

            __int64 word_content_ptr = 0;
            GetOcrWordContent(word, &word_content_ptr);
            const char* word_text = reinterpret_cast<const char*>(word_content_ptr);

            __int64 word_bbox_ptr = 0;
            GetOcrWordBoundingBox(word, &word_bbox_ptr);
            float* word_bbox = reinterpret_cast<float*>(word_bbox_ptr);

            // Optional: print word-level info
            // printf("      Word %lld: %s\n", j, word_text);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cout << "Usage: " << argv[0] << " <image_path>" << endl;
        return 0;
    }

    try {
        string imagePath = argv[1];
        Mat img = imread(imagePath, IMREAD_UNCHANGED);
        if (img.empty()) {
            throw std::runtime_error("Failed to read image: " + imagePath + "\nPlease check if the file exists and the path is correct.");
        }

        OneOcrEngine engine;
        engine.Process(img);

    } catch (const std::exception& e) {
        cerr << "Error: " << e.what() << endl;
        return -1;
    }

    return 0;
}
