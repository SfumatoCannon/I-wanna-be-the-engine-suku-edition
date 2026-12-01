#include "../I wanna be the engine suku edition.h"

using namespace suku;

class RoomConfigPage : public Room
{
public:
	RoomConfigPage() : Room()
	{
		int windowWidth = GameWindow::getLogicalWidth();
		int windowHeight = GameWindow::getLogicalHeight();
		float configElementWidth = windowWidth * 0.5f;
		float configElementHeight = 48;
		auto optionLayout = create<UILayoutVerticalSelectable<ConfigOptionUIElement>>((windowWidth - configElementWidth) / 2, 0);
		optionLayout->setDefaultSubElementSize(configElementWidth, configElementHeight);

		create<PausePage>();
	}
};