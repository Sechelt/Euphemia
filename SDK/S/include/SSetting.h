/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_SSetting
#define H_SSetting

#include <CBDPersist.h>

/*!
 * \brief Base class for classes which provide; read/write, save/load, and signalChanged() for related group of settings such as a pen in a draw app.
 * 
 * 0. Default/Preference
 * 
 *      Default values are hard coded values (typically Qt default) until saved (\sa SSettings::doSave) as Preference after which the preferences are the default.
 *      Preference values are persisted and are silently reloaded at app start to create the starting Context.
 * 
 * 1. Context
 * 
 *      The Preferred values but they can be changed to create a different, temporary, value.
 * 
 * 2. Create New
 * 
 *      New objects are created using the Context.
 *      The Context can be changed (and all connected objects will get notified).
 *      The Context value will remain even after the object is unselected.
 * 
 * 3. Manipulate Existing
 * 
 *      The Context is changed to the values found in the object being manipulated - without notifying any connected objects.
 *      This is done when the object selected - the object will call SSetting::setSelected( ... ).
 *      The Context can be changed (and all connected objects will get notified).
 *      The Context value will remain even after the object is unselected.
 * 
 * \author pharvey (3/13/23)
 */
class SSetting : public QObject 
{
    Q_OBJECT
    /*
     * Derived classes can add Q_PROPERTY macros here allowing access to properties with just a SSetting*.
     */
public:
    SSetting( QObject *pParent = nullptr );                                         /*!< SSettings will take ownership in SSettings::doInsert()                     */

    /*
     * Derived classes can add setters for their properties here.
     * These are called by 'controls' to request a value change.
     * They should do nothing (short circuit) if value is same.
     * They emit signalChanged after value changed. This should be connected to a slot in any interested objects - including 'controls' in thier ie slotRefresh().
     * They should NEVER emit signalSync.
     *
     * void setxxx()            
     */

    /*
     * Derived classes can add setters for their properties here.
     * These set (not request) properties but only notify 'controls' - useful when an object has been 'selected' ie shape in a drawing
     * They should do nothing (short circuit) if value is same.
     * They emit signalSync after value changed. This should be connected to a slot in any interested 'controls' ie slotRefresh()
     * They should NEVER emit signalChanged.
     *
     * void setSelectedxxx( ... );
     */

    /* 
     * Derived classes can add getters.
     * These are called by any connected objects/controls in thier ie slotRefresh()
     * These simply return a property - either directly or indirectly via Q_PROPERTY.
     *
     * t getxxx()
     */

    /*!
     * \brief Get a button that can be used, for example, to invoke a dialog from a tool bar.
     * 
     * In some cases this *is* the tool bar.
     * 
     * DEFAULT: nullptr
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent 
     * 
     * \return QWidget* will be a nullptr if not supported
     */
    virtual QWidget *   getButton( QWidget *pParent );
    /*!
     * \brief Get a widget that can be used in a tool bar.
     * 
     * This widget should contain 1-3 most needed properties and a button to invoke a dialog and popup as may be needed.
     * The properties are usually just from this setting class.
     * This should be suitable for a tool bar; tool bar height and horizontal layout.
     * This should complement \sa getPanelDialog, \sa getPanelPopUp. 
     * 
     * DEFAULT: nullptr
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent 
     * 
     * \return QWidget* will be a nullptr if not supported
     */
    virtual QWidget *   getToolBar( QWidget *pParent );
    /*!
     * \brief Get the panel for this class.
     * 
     * As a guide - only includes properties introduced in this class.
     * This should complement \sa getAdditionalPanels.
     * 
     * \author pharvey (2026-11-30)
     * 
     * \param pParent 
     * 
     * \return QWidget* 
     */
    virtual QWidget *   getPanel( QWidget *pParent );
    /*!
     * \brief Get a widget that can be used in, for example, a popup.
     * 
     * This typically contains the tool bar properties and more.
     * The properties are usually just from this setting class but may be more.
     * This should use a vertical layout - often a form.
     * 
     * DEFAULT: returns \sa getPanel.
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent 
     * 
     * \return QWidget* will be a nullptr if not supported
     */
    virtual QWidget *   getPanelPopUp( QWidget *pParent );
    /*!
     * \brief Get a widget for use in a dialog.
     * 
     * DEFAULT: Combines \sa getPanel and \sa getAdditionalPanels.
     * 
     * \author pharvey (2026-11-30)
     * 
     * \param pParent 
     * 
     * \return QWidget* 
     */
    virtual QWidget *   getPanelDialog( QWidget *pParent );
    /*!
     * \brief Get a widget that shows an example.
     * 
     * This is may be used as a compliment to the panel.
     * The best example of this is example text when selecting a; font, font colors, etc.
     * 
     * DEFAULT: nullptr
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent 
     * 
     * \return QWidget* will be a nullptr if not supported
     */
    virtual QWidget *   getSwatch( QWidget *pParent );
    /*!
     * \brief Get a widget which shows panels from related setting objects.
     * 
     * This can be, but does not have to be, a QToolBox with panel widgets.
     * Should NOT include the panel for this class.
     * 
     * DEFAULT: nullptr
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent 
     * 
     * \return QWidget* will be a nullptr if not supported
     */
    virtual QWidget *   getAdditionalPanels( QWidget *pParent );
    /*!
     * \brief Reset values.
     * 
     * This is useful when going from a state where there are 'selected' object(s) to none 'selected'.
     * 
     * Derived classes may have two versions of all of the properties.
     * For example;
     *      A. property value last set using a setxxx()     - set by controls.
     *      B. property value last set using setSelectxxx() - set by 'object'.
     * Calling this can make B = A and emit signalSync. 
     * 
     * \note Use SSettings::doLoad to reset to startup context.
     * 
     * DEFAULT: noop
     * 
     * \author pharvey (2026-11-29)
     */
    virtual void doReset() {}
    /*!
     * \brief Invoke a dialog.
     * 
     * The dialog will contain \sa getPanelDialog.
     * 
     * \sa SDialog
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pParent       parent widget 
     */
    virtual void doDialog( QWidget *pParent ) = 0;
    /*!
     * \brief These are used to save/load the properties for this class.
     * 
     * The properties can be persisted to save current context (ie when app exits) and/or in a preferences editor. 
     * 
     * \author pharvey (2026-11-27)
     * 
     * \param pdomDoc  
     * \param pdomElem 
     */
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) = 0;                                                                                        
    virtual void doLoad( QDomElement *pdomElem ) = 0;                                                                                                               

signals:                                                                                                                                                            
    void signalChanged();                                                           /*!< notify controls and any other connected objects                            */
    void signalSync();                                                              /*!< notify controls only                                                       */
};

/*!
 * \brief Dialog for editing most SSetting objects..
 *  
 * SDialog uses tool box.
 * LToolsWidget uses panels.
 * 
 * Use case;
 * 
 * 1. LToolsWidget and panel combined with tool box dock
 * 2. tool bar and more button invoking these dialogs
 *  
 *     SDialog dialog( pParent, "SBrush", "Brush" );
 *     dialog.exec();
 *  
 * \param pParent - parent widget
 * \param stringKey - key used for QSSettings::getSetting() and saving dialog geometry.
 * \param stringTitle - window title
 *  
 * \author pharvey (3/14/23)
 */
class SDialog : public QDialog
{
    Q_OBJECT
public:
//    SDialog( QWidget *pParent, const QString &stringKey, const QString &stringTitle = QString() );
//    SDialog( QWidget *pParent, SSetting *pSetting, const QString &stringTitle = QString() );
    SDialog( QWidget *pParent, const QString &stringKey, const QString &stringTitle, QWidget *pPanel );
    ~SDialog();

protected:
    QString stringKey;          /*!< usually setting class name - also used when saving/loading window geometry */

    void doLoadState();
    void doSaveState();
};

#endif

