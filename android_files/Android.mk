LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := main

SDL_PATH := ../SDL
IMGUI_PATH := ../imgui

LOCAL_C_INCLUDES := $(LOCAL_PATH)/$(SDL_PATH)/include \
                    $(LOCAL_PATH)/$(IMGUI_PATH) \
                    $(LOCAL_PATH)/$(IMGUI_PATH)/backends

LOCAL_SRC_FILES := main.cpp editor_ui.cpp \
    $(IMGUI_PATH)/imgui.cpp \
    $(IMGUI_PATH)/imgui_draw.cpp \
    $(IMGUI_PATH)/imgui_tables.cpp \
    $(IMGUI_PATH)/imgui_widgets.cpp \
    $(IMGUI_PATH)/backends/imgui_impl_sdl2.cpp \
    $(IMGUI_PATH)/backends/imgui_impl_opengl3.cpp

LOCAL_SHARED_LIBRARIES := SDL2
LOCAL_LDLIBS := -lGLESv3 -llog
LOCAL_CPPFLAGS += -std=c++17

include $(BUILD_SHARED_LIBRARY)
