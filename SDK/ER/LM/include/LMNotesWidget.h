#ifndef H_LMNotesWidget
#define H_LMNotesWidget

#include "LMObject.h"

class LMNotesWidget : public QTabWidget
{
    Q_OBJECT
public:
    explicit LMNotesWidget( LMObject *pObject, QWidget *pParent );

protected slots:
    void slotDescription();
    void slotAnnotation();

protected:
    LMObject *pObject;
    QTextEdit * pTextEditDescription;
    QTextEdit * pTextEditAnnotation;
};


#endif


