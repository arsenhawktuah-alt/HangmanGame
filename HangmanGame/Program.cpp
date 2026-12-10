#include "MainMenuForm.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
    (void)args;
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    HangmanCore::GameEngine engine;
    String^ exeDir = AppDomain::CurrentDomain->BaseDirectory;
    String^ dataDir = Path::Combine(exeDir, L"data");
    if (!Directory::Exists(dataDir)) {
        String^ devData = Path::GetFullPath(Path::Combine(exeDir, L"..\\..\\HangmanGame\\data"));
        if (Directory::Exists(devData)) {
            exeDir = Path::GetFullPath(Path::Combine(exeDir, L"..\\..\\HangmanGame"));
        } else {
            Directory::CreateDirectory(dataDir);
        }
    }
    engine.Initialize(HangmanApp::UiTheme::ToNative(exeDir));

    HangmanApp::MainMenuForm^ mainForm = gcnew HangmanApp::MainMenuForm(&engine);
    Application::Run(mainForm);
    return 0;
}
