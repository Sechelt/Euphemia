#ifndef H_FRVerticalSlider
#define H_FRVerticalSlider

#include "FRObject.h"

class FRForm;

class FRVerticalSlider : public FRWidget
{
    Q_OBJECT
public:

    explicit FRVerticalSlider( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRVerticalSlider();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Vertical Slider" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


