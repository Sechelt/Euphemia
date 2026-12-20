#ifndef H_FRHorizontalSlider
#define H_FRHorizontalSlider

#include "FRWidget.h"

class FRHorizontalSlider : public FRWidget
{
    Q_OBJECT
public:

    explicit FRHorizontalSlider( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRHorizontalSlider();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Horizontal Slider" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


