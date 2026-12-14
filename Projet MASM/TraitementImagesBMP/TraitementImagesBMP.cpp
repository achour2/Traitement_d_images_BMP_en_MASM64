#include <Windows.h>
#include <shellapi.h>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

#pragma comment(lib, "Shell32.lib")

// ------------------------------------------------------------
// Procedures MASM64 (une procedure distincte par traitement)
// Les noms doivent etre identiques a ceux des lignes PROC / ENDP des .asm
// ------------------------------------------------------------
// (pixels, largeur, hauteur, stride, bpp)
extern "C" void FiltreGris(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
extern "C" void Negatif(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
extern "C" void SymetrieHorizontale(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

// (pixels, largeur, hauteur, stride, bpp, delta) -> 1 = OK, 0 = delta invalide
extern "C" int Luminosite(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t);

// (pixels, largeur, hauteur) - image 24 bits uniquement
extern "C" void Rotation(std::uint8_t*, std::uint32_t, std::uint32_t);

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
    // Enonce : seulement BMP 24 bits, non compresse, hauteur positive
    if (w <= 0 || hs <= 0 || bits != 24) return false;
    im.width = static_cast<std::uint32_t>(w);
    im.height = static_cast<std::uint32_t>(hs);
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

// Affichage automatique : enregistre l'image courante dans un fichier
// temporaire d'apercu (nom different a chaque fois, pour que le
// visualiseur ne garde pas l'ancienne version) puis l'ouvre.
void ShowResult(const Image& im, int& previewCount) {
    const auto previewPath = (std::filesystem::temp_directory_path() /
        (L"TraitementImagesBMP_apercu_" + std::to_wstring(++previewCount) + L".bmp")).wstring();
    if (SaveBmp(previewPath, im)) OpenViewer(previewPath);
    else std::wcerr << L"Impossible de créer l'aperçu.\n";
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
    std::wstring originalPath;   // fichier ouvert au depart : ne doit jamais etre ecrase
    int previewCount = 0;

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
                originalPath = im.path;
                OpenViewer(im.path);                 // affichage de l'image originale
            }
            else {
                std::wcerr << L"BMP invalide ou format non pris en charge (BMP non compressé 24 bits, hauteur positive).\n";
            }
        }
        else if (im.bytes.empty()) {
            std::wcout << L"Ouvrez une image BMP avant de choisir cette option.\n";
        }
        else if (choice == L"2") {
            std::wcout << L"Choisissez un filtre (a, b ou c) : ";
            std::wstring filter;
            std::getline(std::wcin, filter);

            std::uint8_t* px = im.bytes.data() + im.pixelOffset;
            bool applied = false;

            if (filter == L"a" || filter == L"A") {
                FiltreGris(px, im.width, im.height, im.stride, im.bytesPerPixel);
                applied = true;
            }
            else if (filter == L"b" || filter == L"B") {
                Negatif(px, im.width, im.height, im.stride, im.bytesPerPixel);
                applied = true;
            }
            else if (filter == L"c" || filter == L"C") {
                std::wcout << L"Valeur de luminosité (-100 à +100) : ";
                std::wstring text;
                std::getline(std::wcin, text);
                try {
                    const int delta = std::stoi(text);
                    applied = Luminosite(px, im.width, im.height, im.stride,
                        im.bytesPerPixel, delta) != 0;
                    if (!applied) std::wcerr << L"La valeur doit être comprise entre -100 et +100.\n";
                }
                catch (...) {
                    std::wcerr << L"Valeur invalide.\n";
                }
            }
            else {
                std::wcout << L"Filtre invalide.\n";
            }
            if (applied) ShowResult(im, previewCount);    // affichage automatique
        }
        else if (choice == L"3") {
            Rotation(im.bytes.data() + im.pixelOffset, im.width, im.height);
            ShowResult(im, previewCount);                 // affichage automatique
        }
        else if (choice == L"4") {
            SymetrieHorizontale(im.bytes.data() + im.pixelOffset, im.width, im.height, im.stride, im.bytesPerPixel);
            ShowResult(im, previewCount);                 // affichage automatique
        }
        else if (choice == L"5") {
            const auto output = AskPath(L"Nom ou chemin du fichier BMP de sortie : ");
            std::error_code ec;
            if (!output.empty() && std::filesystem::equivalent(output, originalPath, ec)) {
                std::wcerr << L"Choisissez un nom différent de celui de l'image originale.\n";
            }
            else if (!output.empty() && SaveBmp(output, im)) {
                im.path = output;
                std::wcout << L"Image enregistrée.\n";
            }
            else {
                std::wcerr << L"Échec de l'enregistrement.\n";
            }
        }
        else {
            std::wcout << L"Choix invalide.\n";
        }
    }
    return 0;
}
