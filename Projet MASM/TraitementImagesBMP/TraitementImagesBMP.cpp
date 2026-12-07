#include <Windows.h>
#include <shellapi.h>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#pragma comment(lib, "Shell32.lib")

extern "C" void SymetrieHorizontale(std::uint8_t*, std::uint32_t,
                                    std::uint32_t, std::uint32_t, std::uint32_t);

struct Image {
    std::vector<std::uint8_t> bytes;
    std::uint32_t pixelOffset{}, width{}, height{}, stride{}, bytesPerPixel{};
    std::wstring path;
};

std::uint16_t U16(const auto& b, std::size_t p) {
    return static_cast<std::uint16_t>(b[p] | (b[p + 1] << 8));
}
std::uint32_t U32(const auto& b, std::size_t p) {
    return static_cast<std::uint32_t>(b[p]) | (static_cast<std::uint32_t>(b[p + 1]) << 8) |
           (static_cast<std::uint32_t>(b[p + 2]) << 16) | (static_cast<std::uint32_t>(b[p + 3]) << 24);
}
std::int32_t I32(const auto& b, std::size_t p) { return static_cast<std::int32_t>(U32(b, p)); }

bool LoadBmp(const std::wstring& path, Image& im) {
    std::ifstream f(std::filesystem::path(path), std::ios::binary | std::ios::ate);
    if (!f || f.tellg() < 54) return false;
    const auto size = static_cast<std::size_t>(f.tellg());
    im.bytes.resize(size);
    f.seekg(0);
    if (!f.read(reinterpret_cast<char*>(im.bytes.data()), static_cast<std::streamsize>(size))) return false;
    const auto& b = im.bytes;
    if (b[0] != 'B' || b[1] != 'M' || U32(b, 14) < 40 || U16(b, 26) != 1 || U32(b, 30) != 0) return false;
    const auto w = I32(b, 18), hs = I32(b, 22);
    const auto bits = U16(b, 28);
    if (w <= 0 || hs == 0 || hs == INT32_MIN || (bits != 24 && bits != 32)) return false;
    im.width = static_cast<std::uint32_t>(w);
    im.height = static_cast<std::uint32_t>(hs < 0 ? -hs : hs);
    im.bytesPerPixel = bits / 8;
    im.pixelOffset = U32(b, 10);
    const std::uint64_t stride = (static_cast<std::uint64_t>(im.width) * im.bytesPerPixel + 3) & ~3ull;
    if (stride > UINT32_MAX || static_cast<std::uint64_t>(im.pixelOffset) + stride * im.height > size) return false;
    im.stride = static_cast<std::uint32_t>(stride);
    im.path = path;
    return true;
}

bool SaveBmp(const std::wstring& path, const Image& im) {
    std::ofstream f(std::filesystem::path(path), std::ios::binary | std::ios::trunc);
    return f && (f.write(reinterpret_cast<const char*>(im.bytes.data()),
                         static_cast<std::streamsize>(im.bytes.size())), f.good());
}

void OpenViewer(const std::wstring& path) {
    if (reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) <= 32)
        std::wcerr << L"Impossible d'ouvrir le visualiseur d'images.\n";
}

std::wstring AskPath(const wchar_t* message) {
    std::wcout << message;
    std::wstring path;
    std::getline(std::wcin >> std::ws, path);
    return path;
}

void ShowMenu(const Image& im) {
    std::wcout << L"\n========================================\n"
               << L"          TRAITEMENT D'IMAGES BMP\n"
               << L"========================================\n\n";
    if (im.bytes.empty()) {
        std::wcout << L"Image actuelle : aucune\n\n"
                   << L"1. Ouvrir une image BMP\n\n"
                   << L"0. Quitter\n\n"
                   << L"Votre choix : ";
        return;
    }

    std::wcout << L"Image actuelle : " << std::filesystem::path(im.path).filename().wstring()
               << L"\nDimensions : " << im.width << L" x " << im.height << L" pixels\n\n"
               << L"1. Ouvrir une autre image\n\n"
               << L"2. Appliquer un filtre\n"
               << L"   a. Niveaux de gris\n"
               << L"   b. Négatif\n"
               << L"   c. Luminosité\n\n"
               << L"3. Rotation de l'image\n"
               << L"4. Symétrie horizontale\n\n"
               << L"5. Enregistrer sous...\n\n"
               << L"0. Quitter\n\n"
               << L"Votre choix : ";
}

int wmain() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Image im;
    const auto preview = (std::filesystem::temp_directory_path() / L"TraitementImagesBMP_apercu.bmp").wstring();

    for (;;) {
        ShowMenu(im);
        std::wstring choice;
        if (!std::getline(std::wcin, choice)) break;

        if (choice == L"0") break;
        if (choice == L"1") {
            const wchar_t* prompt = im.bytes.empty()
                ? L"Chemin du fichier BMP à ouvrir : "
                : L"Chemin du nouveau fichier BMP : ";
            Image other;
            if (LoadBmp(AskPath(prompt), other)) {
                im = std::move(other);
                OpenViewer(im.path);
            } else {
                std::wcerr << L"BMP invalide ou format non pris en charge (BMP non compressé 24/32 bits).\n";
            }
        } else if (im.bytes.empty()) {
            std::wcout << L"Ouvrez une image BMP avant de choisir cette option.\n";
        } else if (choice == L"2") {
            std::wcout << L"Choisissez un filtre (a, b ou c) : ";
            std::wstring filter;
            std::getline(std::wcin, filter);
            std::wcout << L"Ce filtre sera disponible lorsque sa procédure de traitement sera ajoutée.\n";
        } else if (choice == L"3") {
            std::wcout << L"La rotation sera disponible lorsque sa procédure de traitement sera ajoutée.\n";
        } else if (choice == L"4") {
            SymetrieHorizontale(im.bytes.data() + im.pixelOffset, im.width, im.height, im.stride, im.bytesPerPixel);
            if (SaveBmp(preview, im)) OpenViewer(preview);
            else std::wcerr << L"Impossible de créer l'aperçu.\n";
        } else if (choice == L"5") {
            const auto output = AskPath(L"Nom ou chemin du fichier BMP de sortie : ");
            if (!output.empty() && SaveBmp(output, im)) {
                im.path = output;
                std::wcout << L"Image enregistrée.\n";
            } else {
                std::wcerr << L"Échec de l'enregistrement.\n";
            }
        } else {
            std::wcout << L"Choix invalide.\n";
        }
    }
    return 0;
}
