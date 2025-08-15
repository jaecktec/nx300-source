/*
 *  Copyright (C) 2007 Alp Toker <alp@atoker.com>
 *  Copyright (C) 2008 Nuanti Ltd.
 *  Copyright (C) 2008 INdT - Instituto Nokia de Tecnologia
 *  Copyright (C) 2009-2010 ProFUSION embedded systems
 *  Copyright (C) 2009-2010 Samsung Electronics
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "config.h"
#include "EditorClientEfl.h"

#include "Editor.h"
#include "EventNames.h"
#include "FocusController.h"
#include "Frame.h"
#include "KeyboardEvent.h"
#include "NotImplemented.h"
#include "Page.h"
#include "PlatformKeyboardEvent.h"
#include "Settings.h"
#include "UndoStep.h"
#include <vconf.h>
#include "WindowsKeyboardCodes.h"
#include "ewk_private.h"

#if ENABLE(TIZEN_CONTEXT_MENU)
#include "ContextMenuController.h"
#include "HTMLNames.h"
#endif

#if ENABLE(TIZEN_ISF_PORT)
#include <Ecore.h>
#include <Ecore_IMF.h>
#include <Evas.h>
#endif

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
#include <Elementary.h>
#endif

namespace WebCore {

#define ISE_KEY_FLUSH "0x8001"

#if ENABLE(TIZEN_ISF_PORT)
static void setCursorPosition(Evas_Object* view)
{
    LOG(ISF, "%s\n", __func__);
    if (!view)
        return;

    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(view);
    if (!imContext)
        return;

    Frame* frame = ewk_view_core_page_get(view)->focusController()->focusedOrMainFrame();
    if (!frame)
        return;

    Position base = frame->selection()->base();
    Node* baseNode = base.containerNode();
    int offset = 0;
    if (base.isNotNull() && baseNode)
        offset = baseNode->isTextNode() ? base.offsetInContainerNode() : 0;

    ecore_imf_context_cursor_position_set(imContext, offset);
    LOG(ISF, "Cursor position : %d\n", offset);
}

static Eina_Bool imf_context_retrieve_surrounding_cb(void* data, Ecore_IMF_Context* ctx, char** text, int* cursorPos)
{
    LOG(ISF, "%s\n", __func__);
    Evas_Object* view = (Evas_Object*)data;
    if (!view)
        return EINA_FALSE;

    Frame* focusedFrame = ewk_view_core_page_get(view)->focusController()->focusedOrMainFrame();
    if (!focusedFrame)
        return EINA_FALSE;

    Position base = focusedFrame->selection()->base();
    Node* baseNode = base.containerNode();
    if (base.isNull() && !baseNode) {
        *cursorPos = 0;
        *text = strdup("");
    } else {
        *cursorPos = baseNode->isTextNode() ? base.offsetInContainerNode() : 0;
        *text = *cursorPos ? strdup(baseNode->textContent().utf8().data()) : strdup("");
    }

    LOG(ISF, "Retrieve surrounding text : %s pos : %d\n", *text, *cursorPos);
    return EINA_TRUE;
}

static Eina_Bool imfEventCommitCb(void* client, int type, void* event)
{
    LOG(ISF, "%s\n", __func__);

    EditorClientEfl* editorClientEfl = static_cast<EditorClientEfl*>(client);
    if (!editorClientEfl)
        return ECORE_CALLBACK_PASS_ON;

    Evas_Object* view = editorClientEfl->webView();
    Ecore_IMF_Event_Commit* ev = static_cast<Ecore_IMF_Event_Commit*>(event);
    if (!ev || ev->ctx != ewk_view_core_imContext_get(view))
        return ECORE_CALLBACK_PASS_ON;

    Frame* frame = ewk_view_core_page_get(view)->focusController()->focusedOrMainFrame();
    if (!frame)
        return ECORE_CALLBACK_PASS_ON;

    if (editorClientEfl->preventNextCompositionCommit()) {
        editorClientEfl->setPreventNextCompositionCommit(false);
        ecore_imf_context_focus_in(ev->ctx);
        return ECORE_CALLBACK_DONE;
    }

    LOG(ISF, "enter:%s\n", ev->str);
    frame->editor()->confirmComposition(String::fromUTF8(ev->str));

    // Notify the Input Method Context that a change in the cursor position has been made
    setCursorPosition(view);

    return ECORE_CALLBACK_DONE;
}


static Eina_Bool imfEventChangedCb(void* client, int type, void* event)
{
    LOG(ISF, "%s\n", __func__);

    EditorClientEfl* editorClientEfl = static_cast<EditorClientEfl*>(client);
    if (!editorClientEfl)
        return ECORE_CALLBACK_PASS_ON;

    Evas_Object* view = editorClientEfl->webView();
    Ecore_IMF_Event_Commit* ev = static_cast<Ecore_IMF_Event_Commit*>(event);
    if (!ev || ev->ctx != ewk_view_core_imContext_get(view))
        return ECORE_CALLBACK_PASS_ON;

    Frame* frame = ewk_view_core_page_get(view)->focusController()->focusedOrMainFrame();
    if (!frame || !frame->editor()->canEdit())
        return ECORE_CALLBACK_PASS_ON;

    char* preeditStr;
    ecore_imf_context_preedit_string_get(ev->ctx, &preeditStr, 0);
    if (!preeditStr)
        return ECORE_CALLBACK_PASS_ON;

    Evas_Object* ewkFrame = ewk_view_frame_focused_get(view);
    if (!ewkFrame)
        ewkFrame = ewk_view_frame_main_get(view);
    if (!ewkFrame)
        return ECORE_CALLBACK_PASS_ON;

    int x, y, w, h, scrollX, scrollY, viewX, viewY;
    ewk_frame_caret_position_get(ewkFrame, &x, &y, &w, &h);
    ewk_frame_scroll_pos_get(ewkFrame, &scrollX, &scrollY);
    evas_object_geometry_get(view, &viewX, &viewY, NULL, NULL);
    x = x - scrollX + viewX;
    y = y - scrollY + viewY;
    ecore_imf_context_cursor_location_set(ev->ctx, x, y, w, h);

    String preeditString = String::fromUTF8(preeditStr);
    Vector<CompositionUnderline> underlines;
    underlines.append(CompositionUnderline(0, preeditString.length(), Color(0, 0, 0), false));
    frame->editor()->setComposition(preeditString, underlines, 1, 0);

    // Notify the Input Method Context that a change in the cursor position has been made
    setCursorPosition(view);

    return ECORE_CALLBACK_DONE;
}

static void imfInputPanelStateEventCb(void *data, Ecore_IMF_Context *ctx, int value)
{
    if (value == ECORE_IMF_INPUT_PANEL_STATE_HIDE) {
        // remove focus when INPUT_PANEL is hided
        EditorClientEfl* editorClientEfl = static_cast<EditorClientEfl *>(data);
        Evas_Object* view = editorClientEfl->webView();
        WebCore::FocusController* focusController = ewk_view_core_page_get(view)->focusController();
        if (focusController) {
#if ENABLE(TIZEN_CONTEXT_MENU)
            Frame* focusedFrame = focusController->focusedOrMainFrame();
            if (focusedFrame && focusedFrame->document() && focusedFrame->document()->focusedNode()) {
                Node* node = focusedFrame->document()->focusedNode();
                if (node->nodeType() == Node::ELEMENT_NODE && node->hasTagName(HTMLNames::inputTag)) {
                    ContextMenuController* contextMenuController = ewk_view_core_page_get(view)->contextMenuController();
                    if (contextMenuController)
                        contextMenuController->clearContextMenu();
                }
            }
#endif
            focusController->setActive(false);
            focusController->setFocused(false);
        }
        evas_object_smart_callback_call(editorClientEfl->webView(), "editorclient,ime,closed", 0);
    } else if (value == ECORE_IMF_INPUT_PANEL_STATE_SHOW) {
        // set focus when INPUT_PANEL is shown to show the caret for editable node
        EditorClientEfl* editorClientEfl = static_cast<EditorClientEfl *>(data);
        Evas_Object* view = editorClientEfl->webView();
        WebCore::FocusController* focusController = ewk_view_core_page_get(view)->focusController();
        if (focusController) {
            if (Frame* frame = focusController->focusedOrMainFrame())
                focusController->setFocusedFrame(frame);
            focusController->setActive(true);
            focusController->setFocused(true);
        }
        evas_object_smart_callback_call(editorClientEfl->webView(), "editorclient,ime,opened", 0);
    }
}
#endif

void EditorClientEfl::willSetInputMethodState()
{
    notImplemented();
}

void EditorClientEfl::setInputMethodState(bool active)
{
#if ENABLE(TIZEN_ISF_PORT)
    LOG(ISF, "%s active? = %d, mouse pressed? = %d\n", __func__, active, m_mousePressed);

    // do not show imf if the input field is not pressed, but we can hide it

#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
    if ((active && m_mousePressed) || (active && ewk_view_show_ime_on_autofocus_get(m_view)))
#else
    if (active && m_mousePressed)
#endif //TIZEN_AUTOFOCUS_BLOCK
        m_inputMethodChangeState = Show;
    else if (!active)
        m_inputMethodChangeState = Hide;

#if ENABLE(TIZEN_AUTOFOCUS_BLOCK)
    // handleInputMethodMouseRelease currently is repsonsible only for showing keyboard,
    // when setInputMethodState is called via autofocus we have to call it explicitly.
    if (m_inputMethodChangeState == Hide || (!m_mousePressed && ewk_view_show_ime_on_autofocus_get(m_view)))
        handleInputMethodState();
#endif
    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if(imContext) 
        ecore_imf_context_prediction_allow_set(imContext, false); 
#else
    ewk_view_input_method_state_set(m_view, active);
#endif // TIZEN_ISF_PORT
}

#if ENABLE(TIZEN_ISF_PORT)
bool EditorClientEfl::getInputMethodState()
{
    Ecore_IMF_Input_Panel_State state;

    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if (!imContext)
        return false;

    state = ecore_imf_context_input_panel_state_get(imContext);
    if (state == ECORE_IMF_INPUT_PANEL_STATE_SHOW)
        return true;
    return false;
}
#endif

bool EditorClientEfl::shouldDeleteRange(Range*)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldShowDeleteInterface(HTMLElement*)
{
    return false;
}

bool EditorClientEfl::isContinuousSpellCheckingEnabled()
{
    notImplemented();
    return false;
}

bool EditorClientEfl::isGrammarCheckingEnabled()
{
    notImplemented();
    return false;
}

int EditorClientEfl::spellCheckerDocumentTag()
{
    notImplemented();
    return 0;
}

bool EditorClientEfl::shouldBeginEditing(Range*)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldEndEditing(Range*)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldInsertText(const String&, Range*, EditorInsertAction)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldChangeSelectedRange(Range*, Range*, EAffinity, bool)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldApplyStyle(CSSStyleDeclaration*, Range*)
{
    notImplemented();
    return true;
}

bool EditorClientEfl::shouldMoveRangeAfterDelete(Range*, Range*)
{
    notImplemented();
    return true;
}

void EditorClientEfl::didBeginEditing()
{
    notImplemented();
}

void EditorClientEfl::respondToChangedContents()
{
    Evas_Object* frame = ewk_view_frame_focused_get(m_view);

    if (!frame)
        frame = ewk_view_frame_main_get(m_view);

    if (!frame)
        return;

    ewk_frame_editor_client_contents_changed(frame);
}

void EditorClientEfl::respondToChangedSelection(Frame* coreFrame)
{
    if (!coreFrame)
        return;

    if (coreFrame->editor() && coreFrame->editor()->ignoreCompositionSelectionChange())
        return;

    Evas_Object* webFrame = EWKPrivate::kitFrame(coreFrame);
    ewk_frame_editor_client_selection_changed(webFrame);
}

void EditorClientEfl::didEndEditing()
{
    notImplemented();
}

void EditorClientEfl::didWriteSelectionToPasteboard()
{
    notImplemented();
}

void EditorClientEfl::didSetSelectionTypesForPasteboard()
{
    notImplemented();
}

void EditorClientEfl::registerUndoStep(WTF::PassRefPtr<UndoStep> step)
{
    if (!m_isInRedo)
        redoStack.clear();
    undoStack.prepend(step);
}

void EditorClientEfl::registerRedoStep(WTF::PassRefPtr<UndoStep> step)
{
    redoStack.prepend(step);
}

void EditorClientEfl::clearUndoRedoOperations()
{
    undoStack.clear();
    redoStack.clear();
}

bool EditorClientEfl::canCopyCut(Frame*, bool defaultValue) const
{
    return defaultValue;
}

bool EditorClientEfl::canPaste(Frame*, bool defaultValue) const
{
    return defaultValue;
}

bool EditorClientEfl::canUndo() const
{
    return !undoStack.isEmpty();
}

bool EditorClientEfl::canRedo() const
{
    return !redoStack.isEmpty();
}

void EditorClientEfl::undo()
{
    if (canUndo()) {
        RefPtr<WebCore::UndoStep> step = undoStack.takeFirst();
        step->unapply();
    }
}

void EditorClientEfl::redo()
{
    if (canRedo()) {
        RefPtr<WebCore::UndoStep> step = redoStack.takeFirst();

        ASSERT(!m_isInRedo);
        m_isInRedo = true;
        step->reapply();
        m_isInRedo = false;
    }
}

bool EditorClientEfl::shouldInsertNode(Node*, Range*, EditorInsertAction)
{
    notImplemented();
    return true;
}

void EditorClientEfl::pageDestroyed()
{
    delete this;
}

bool EditorClientEfl::smartInsertDeleteEnabled()
{
    notImplemented();
    return false;
}

bool EditorClientEfl::isSelectTrailingWhitespaceEnabled()
{
    notImplemented();
    return false;
}

void EditorClientEfl::toggleContinuousSpellChecking()
{
    notImplemented();
}

void EditorClientEfl::toggleGrammarChecking()
{
    notImplemented();
}

static const unsigned CtrlKey = 1 << 0;
static const unsigned AltKey = 1 << 1;
static const unsigned ShiftKey = 1 << 2;

struct KeyDownEntry {
    unsigned virtualKey;
    unsigned modifiers;
    const char* name;
};

struct KeyPressEntry {
    unsigned charCode;
    unsigned modifiers;
    const char* name;
};

static const KeyDownEntry keyDownEntries[] = {
    { VK_LEFT,   0,                  "MoveLeft"                                    },
    { VK_LEFT,   ShiftKey,           "MoveLeftAndModifySelection"                  },
    { VK_LEFT,   CtrlKey,            "MoveWordLeft"                                },
    { VK_LEFT,   CtrlKey | ShiftKey, "MoveWordLeftAndModifySelection"              },
    { VK_RIGHT,  0,                  "MoveRight"                                   },
    { VK_RIGHT,  ShiftKey,           "MoveRightAndModifySelection"                 },
    { VK_RIGHT,  CtrlKey,            "MoveWordRight"                               },
    { VK_RIGHT,  CtrlKey | ShiftKey, "MoveWordRightAndModifySelection"             },
    { VK_UP,     0,                  "MoveUp"                                      },
    { VK_UP,     ShiftKey,           "MoveUpAndModifySelection"                    },
    { VK_PRIOR,  ShiftKey,           "MovePageUpAndModifySelection"                },
    { VK_DOWN,   0,                  "MoveDown"                                    },
    { VK_DOWN,   ShiftKey,           "MoveDownAndModifySelection"                  },
    { VK_NEXT,   ShiftKey,           "MovePageDownAndModifySelection"              },
    { VK_PRIOR,  0,                  "MovePageUp"                                  },
    { VK_NEXT,   0,                  "MovePageDown"                                },
    { VK_HOME,   0,                  "MoveToBeginningOfLine"                       },
    { VK_HOME,   ShiftKey,           "MoveToBeginningOfLineAndModifySelection"     },
    { VK_HOME,   CtrlKey,            "MoveToBeginningOfDocument"                   },
    { VK_HOME,   CtrlKey | ShiftKey, "MoveToBeginningOfDocumentAndModifySelection" },

    { VK_END,    0,                  "MoveToEndOfLine"                             },
    { VK_END,    ShiftKey,           "MoveToEndOfLineAndModifySelection"           },
    { VK_END,    CtrlKey,            "MoveToEndOfDocument"                         },
    { VK_END,    CtrlKey | ShiftKey, "MoveToEndOfDocumentAndModifySelection"       },

    { VK_BACK,   0,                  "DeleteBackward"                              },
    { VK_BACK,   ShiftKey,           "DeleteBackward"                              },
    { VK_DELETE, 0,                  "DeleteForward"                               },
    { VK_BACK,   CtrlKey,            "DeleteWordBackward"                          },
    { VK_DELETE, CtrlKey,            "DeleteWordForward"                           },

    { 'B',       CtrlKey,            "ToggleBold"                                  },
    { 'I',       CtrlKey,            "ToggleItalic"                                },

    { VK_ESCAPE, 0,                  "Cancel"                                      },
    { VK_OEM_PERIOD, CtrlKey,        "Cancel"                                      },
    { VK_TAB,    0,                  "InsertTab"                                   },
    { VK_TAB,    ShiftKey,           "InsertBacktab"                               },
    { VK_RETURN, 0,                  "InsertNewline"                               },
    { VK_RETURN, CtrlKey,            "InsertNewline"                               },
    { VK_RETURN, AltKey,             "InsertNewline"                               },
    { VK_RETURN, AltKey | ShiftKey,  "InsertNewline"                               },
};

static const KeyPressEntry keyPressEntries[] = {
    { '\t',   0,                  "InsertTab"                                   },
    { '\t',   ShiftKey,           "InsertBacktab"                               },
    { '\r',   0,                  "InsertNewline"                               },
    { '\r',   CtrlKey,            "InsertNewline"                               },
    { '\r',   AltKey,             "InsertNewline"                               },
    { '\r',   AltKey | ShiftKey,  "InsertNewline"                               },
};

const char* EditorClientEfl::interpretKeyEvent(const KeyboardEvent* event)
{
    ASSERT(event->type() == eventNames().keydownEvent || event->type() == eventNames().keypressEvent);

    static HashMap<int, const char*>* keyDownCommandsMap = 0;
    static HashMap<int, const char*>* keyPressCommandsMap = 0;

    if (!keyDownCommandsMap) {
        keyDownCommandsMap = new HashMap<int, const char*>;
        keyPressCommandsMap = new HashMap<int, const char*>;

        for (size_t i = 0; i < WTF_ARRAY_LENGTH(keyDownEntries); ++i)
            keyDownCommandsMap->set(keyDownEntries[i].modifiers << 16 | keyDownEntries[i].virtualKey, keyDownEntries[i].name);

        for (size_t i = 0; i < WTF_ARRAY_LENGTH(keyPressEntries); ++i)
            keyPressCommandsMap->set(keyPressEntries[i].modifiers << 16 | keyPressEntries[i].charCode, keyPressEntries[i].name);
    }

    unsigned modifiers = 0;
    if (event->shiftKey())
        modifiers |= ShiftKey;
    if (event->altKey())
        modifiers |= AltKey;
    if (event->ctrlKey())
        modifiers |= CtrlKey;

    if (event->type() == eventNames().keydownEvent) {
        int mapKey = modifiers << 16 | event->keyCode();
        return mapKey ? keyDownCommandsMap->get(mapKey) : 0;
    }

    int mapKey = modifiers << 16 | event->charCode();
    return mapKey ? keyPressCommandsMap->get(mapKey) : 0;
}

bool EditorClientEfl::handleEditingKeyboardEvent(KeyboardEvent* event)
{
    Node* node = event->target()->toNode();
    ASSERT(node);
    Frame* frame = node->document()->frame();
    ASSERT(frame);

    const PlatformKeyboardEvent* keyEvent = event->keyEvent();
    if (!keyEvent)
        return false;

    if (!frame->settings())
        return false;

    bool caretBrowsing = frame->settings()->caretBrowsingEnabled();
    if (caretBrowsing) {
        switch (keyEvent->windowsVirtualKeyCode()) {
        case VK_LEFT:
            frame->selection()->modify(keyEvent->shiftKey() ? FrameSelection::AlterationExtend : FrameSelection::AlterationMove,
                                       DirectionLeft,
                                       keyEvent->ctrlKey() ? WordGranularity : CharacterGranularity,
                                       UserTriggered);
            return true;
        case VK_RIGHT:
            frame->selection()->modify(keyEvent->shiftKey() ? FrameSelection::AlterationExtend : FrameSelection::AlterationMove,
                                       DirectionRight,
                                       keyEvent->ctrlKey() ? WordGranularity : CharacterGranularity,
                                       UserTriggered);
            return true;
        case VK_UP:
            frame->selection()->modify(keyEvent->shiftKey() ? FrameSelection::AlterationExtend : FrameSelection::AlterationMove,
                                       DirectionBackward,
                                       keyEvent->ctrlKey() ? ParagraphGranularity : LineGranularity,
                                       UserTriggered);
            return true;
        case VK_DOWN:
            frame->selection()->modify(keyEvent->shiftKey() ? FrameSelection::AlterationExtend : FrameSelection::AlterationMove,
                                       DirectionForward,
                                       keyEvent->ctrlKey() ? ParagraphGranularity : LineGranularity,
                                       UserTriggered);
            return true;
        }
    }

    Editor::Command command = frame->editor()->command(interpretKeyEvent(event));

    if (keyEvent->type() == PlatformEvent::RawKeyDown) {
        // WebKit doesn't have enough information about mode to decide how commands that just insert text if executed via Editor should be treated,
        // so we leave it upon WebCore to either handle them immediately (e.g. Tab that changes focus) or let a keypress event be generated
        // (e.g. Tab that inserts a Tab character, or Enter).
        return !command.isTextInsertion() && command.execute(event);
    }

    if (command.execute(event))
        return true;

    // Don't insert null or control characters as they can result in unexpected behaviour
    if (event->charCode() < ' ')
        return false;

    // Don't insert anything if a modifier is pressed
    if (keyEvent->ctrlKey() || keyEvent->altKey())
        return false;

    return frame->editor()->insertText(event->keyEvent()->text(), event);
}

void EditorClientEfl::handleKeyboardEvent(KeyboardEvent* event)
{
    if (handleEditingKeyboardEvent(event))
#if ENABLE(TIZEN_ISF_PORT)
    {
        if ((event->keyCode() == VK_BACK) || (event->keyCode() == VK_RETURN)) {
            // Notify the Input Method Context that a change in the cursor position has been made
            setCursorPosition(m_view);
        }
        event->setDefaultHandled();
    }
#else
        event->setDefaultHandled();
#endif
}

void EditorClientEfl::handleInputMethodKeydown(KeyboardEvent* event)
{
#if ENABLE(TIZEN_ISF_PORT)
    Frame* frame = ewk_view_core_page_get(m_view)->focusController()->focusedOrMainFrame();

    if (!frame || !frame->editor()->canEdit())
        return;

    if (event->keyIdentifier() == ISE_KEY_FLUSH)
        return;

    m_preventNextCompositionCommit = false;

    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if (imContext)
        ecore_imf_context_focus_in(imContext);
#endif
}

#if ENABLE(TIZEN_ISF_PORT)
void EditorClientEfl::handleInputMethodMousePress()
{
    // we set the m_mousePressed true to show imf only if the input field is clicked
    m_mousePressed = true;

    Frame* frame = ewk_view_core_page_get(m_view)->focusController()->focusedOrMainFrame();

    if (!frame || !frame->editor()->canEdit())
        return;

    char* preeditString;
    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if (!imContext)
        return;

    ecore_imf_context_preedit_string_get(imContext, &preeditString, 0);

    if (!preeditString)
        return;

    if (!strlen(preeditString))
        return;

    frame->editor()->confirmComposition();
    m_preventNextCompositionCommit = true;
    ecore_imf_context_focus_out(imContext);
}

void EditorClientEfl::handleInputMethodMouseRelease()
{
    // we set the m_mousePressed false to show imf only if the input field is clicked
    m_mousePressed = false;

    handleInputMethodState();
}

/*
struct {
    char* name;
    unsigned int ewk_imh;
    char* value;
    char* id;
} input_info;
*/

void EditorClientEfl::handleInputMethodState()
{
    bool active;
    switch (m_inputMethodChangeState) {
    case NoChange:
        // Notify the Input Method Context that a change in the cursor position has been made
        setCursorPosition(m_view);
        return;
    case Hide:
        active = false;
        break;
    case Show:
        active = true;
        break;
    default:
        return;
    }

    if (!m_view)
        return;

    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if (!imContext)
        return;

    // get input method hints
    ewk_view_input_method_state_set(m_view, active);
    unsigned int imh = ewk_view_imh_get(m_view);

#if ENABLE(TIZEN_INPUT_TAG_SUPPORT)
    unsigned int typesForCustomIMF = EWK_IMH_COLOR | EWK_IMH_DATE | EWK_IMH_DATETIME | EWK_IMH_DATETIMELOCAL | EWK_IMH_MONTH | EWK_IMH_TIME | EWK_IMH_WEEK;

    if (imh & typesForCustomIMF)
        active = false;
    else
#endif
    // show ime for password input field
    if (imh & EWK_IMH_PASSWORD)
        active = true;

    if (active) {
        int is_global;
        vconf_get_int("memory/browser/is_global", &is_global);
        if (imh & EWK_IMH_TELEPHONE)
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_PHONENUMBER);
        else if (imh & EWK_IMH_NUMBER)
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_NUMBERONLY);
        else if (imh & EWK_IMH_EMAIL)
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_EMAIL);
        else if (imh & EWK_IMH_URL)
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_URL);
        else if (is_global || (imh & EWK_IMH_PASSWORD))
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_NORMAL);
        else
            ecore_imf_context_input_panel_layout_set(imContext, ECORE_IMF_INPUT_PANEL_LAYOUT_IP);

        // show input panel
        ecore_imf_context_input_panel_show(imContext);
        ecore_imf_context_focus_in(imContext);
        ecore_imf_context_client_canvas_set(imContext, evas_object_evas_get(m_view));
        evas_object_focus_set(m_view, EINA_TRUE);

        int* temp = 0;

        evas_object_smart_callback_call(m_view, "ime,request,showing", (void*)temp);
        setCursorPosition(m_view);
    } else {
        ecore_imf_context_input_panel_hide(imContext);
        ecore_imf_context_focus_out(imContext);
    }

    m_inputMethodChangeState = NoChange;
}
#endif

#if ENABLE(TIZEN_ISF_PORT)
EditorClientEfl::EditorClientEfl(Evas_Object* view)
    : m_isInRedo(false)
    , m_view(view)
    , m_event_imf_changed(0)
    , m_event_imf_commit(0)
    , m_preventNextCompositionCommit(false)
    , m_mousePressed(false)
    , m_inputMethodChangeState(NoChange)
{
    ASSERT(m_view);

    // Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(view);
    // XXX really critical? ASSERT(imContext);
    m_event_imf_changed = ecore_event_handler_add(ECORE_IMF_EVENT_PREEDIT_CHANGED, imfEventChangedCb,
                                                         this);
    m_event_imf_commit = ecore_event_handler_add(ECORE_IMF_EVENT_COMMIT, imfEventCommitCb, this);
    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(view);
    if (imContext) {
        ecore_imf_context_input_panel_event_callback_add(imContext, ECORE_IMF_INPUT_PANEL_STATE_EVENT,
                                                           imfInputPanelStateEventCb, this);
        ecore_imf_context_client_canvas_set(imContext, evas_object_evas_get(m_view));

        // Set the callback to be used on get_surrounding request (Auto capitalization)
        ecore_imf_context_retrieve_surrounding_callback_set(imContext, imf_context_retrieve_surrounding_cb, m_view);

        ecore_imf_context_input_panel_enabled_set(imContext, EINA_FALSE);
    }
}
#else
EditorClientEfl::EditorClientEfl(Evas_Object* view)
    : m_isInRedo(false)
    , m_view(view)
{
    notImplemented();
}
#endif

EditorClientEfl::~EditorClientEfl()
{
#if ENABLE(TIZEN_ISF_PORT)       
    ecore_event_handler_del(m_event_imf_changed);
    ecore_event_handler_del(m_event_imf_commit);
    Ecore_IMF_Context* imContext = ewk_view_core_imContext_get(m_view);
    if (imContext)
        ecore_imf_context_input_panel_event_callback_del(imContext, ECORE_IMF_INPUT_PANEL_STATE_EVENT,
                                                            imfInputPanelStateEventCb);
#else
    notImplemented();
#endif
}

void EditorClientEfl::textFieldDidBeginEditing(Element*)
{
}

void EditorClientEfl::textFieldDidEndEditing(Element*)
{
    notImplemented();
}

void EditorClientEfl::textDidChangeInTextField(Element*)
{
    notImplemented();
}

bool EditorClientEfl::doTextFieldCommandFromEvent(Element*, KeyboardEvent*)
{
    return false;
}

void EditorClientEfl::textWillBeDeletedInTextField(Element*)
{
    notImplemented();
}

void EditorClientEfl::textDidChangeInTextArea(Element*)
{
    notImplemented();
}

void EditorClientEfl::ignoreWordInSpellDocument(const String&)
{
    notImplemented();
}

void EditorClientEfl::learnWord(const String&)
{
    notImplemented();
}

void EditorClientEfl::checkSpellingOfString(const UChar*, int, int*, int*)
{
    notImplemented();
}

String EditorClientEfl::getAutoCorrectSuggestionForMisspelledWord(const String&)
{
    notImplemented();
    return String();
}

void EditorClientEfl::checkGrammarOfString(const UChar*, int, Vector<GrammarDetail>&, int*, int*)
{
    notImplemented();
}

void EditorClientEfl::updateSpellingUIWithGrammarString(const String&, const GrammarDetail&)
{
    notImplemented();
}

void EditorClientEfl::updateSpellingUIWithMisspelledWord(const String&)
{
    notImplemented();
}

void EditorClientEfl::showSpellingUI(bool)
{
    notImplemented();
}

bool EditorClientEfl::spellingUIIsShowing()
{
    notImplemented();
    return false;
}

void EditorClientEfl::getGuessesForWord(const String& word, const String& context, Vector<String>& guesses)
{
    notImplemented();
}

#if ENABLE(TIZEN_WEBKIT_PASTEBOARD)
void EditorClientEfl::writeDataToClipboardWithType(const String& data, Pasteboard::PasteboardDataType type)
{
    if (!m_view)
        return;

    switch (type) {
    case Pasteboard::PlainText:
    case Pasteboard::Markup:
        elm_cnp_selection_set(elm_object_parent_widget_get(m_view), ELM_SEL_TYPE_CLIPBOARD,
                ELM_SEL_FORMAT_HTML, data.utf8().data(), 0);
        break;
    case Pasteboard::ImageURI:
        // FIXME We pass data.length() + 1 because of a bug in elementary which adds some random characters
        // to copied image path. '+1' should be removed when the bug will be fixed on elementary side.
        elm_cnp_selection_set(elm_object_parent_widget_get(m_view), ELM_SEL_TYPE_CLIPBOARD,
                ELM_SEL_FORMAT_IMAGE, data.utf8().data(), data.length() + 1);
        break;
    default:
        break;
    }
}
#endif

}
