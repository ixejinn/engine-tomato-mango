#ifndef MANGO_MAINMENUBAR_H
#define MANGO_MAINMENUBAR_H

#include "ECS/SystemFramework/SystemConstants.h"

namespace tomato
{
	struct EditorContext;

	enum class PendingAction
	{
		None,
		NewScene,
		OpenScene,
		Exit,
	};

	class MainMenuBar
	{
	public:
		void Draw(EditorContext&, RunMode&);

	private:
		void MenuFile(EditorContext&);
		void MenuView(EditorContext&);
		void MenuTools(EditorContext&);
		void MenuProject(EditorContext&);

		void EditModeButton(EditorContext&, RunMode&);

		void NewScene(EditorContext&);
		void OpenScene(EditorContext&);
		void Save(EditorContext&);
		void SaveAs(EditorContext&);
		void ReLoadScene(EditorContext&);

		void OpenProjectSettings(EditorContext&);
		void DrawLayerMatrix(EditorContext&);

		void OpenPopupModal(EditorContext&);
		void ExecutePendingAction(EditorContext&, bool);
		void ProcessShortcuts(EditorContext&);

		void ShowCPUProfilerWindow(EditorContext&);

	private:
		PendingAction pendingAction_ = PendingAction::None;
		bool openNotSavedPopup = false;
		bool openProjectSettings = false;

		bool modeBtnClicked = false;

		bool showNetworkHUD = false;
		bool showCPUProfiler = false;
	};
}
#endif // !MANGO_MAINMENUBAR_H
