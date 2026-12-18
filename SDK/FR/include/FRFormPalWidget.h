#ifndef H_FRFormPalWidget
#define H_FRFormPalWidget

#include <DDiagramPalWidget.h>

class DDiagramEditorWidget;

class FRFormPalWidget: public DDiagramPalWidget
{
    Q_OBJECT
public:
    FRFormPalWidget( DDiagramEditorWidget *pEditor, QWidget *pParent = nullptr );
    virtual ~FRFormPalWidget();
};

/*****************************************************************************************************
 *
 ******************************************************************************************************/
class FRForm2PalWidget: public AWPalWidget
{
    Q_OBJECT
public:
    FRForm2PalWidget( AWEditorWidget *pEditor, QWidget *pParent = nullptr );
    virtual ~FRForm2PalWidget();

protected:
    WStackedWidget *pStackedWidget;
};

#endif


