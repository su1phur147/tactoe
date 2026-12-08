# ============================================================
#  Raylib + MinGW-w64 构建脚本
#
#  常用命令（在项目根目录执行）:
#    mingw32-make                  构建 Debug 版本   -> build/debug/tactoe.exe
#    mingw32-make BUILD=release    构建 Release 版本 -> build/release/tactoe.exe
#    mingw32-make run              构建并运行 Debug 版本
#    mingw32-make clean            清理构建产物（build/debug、build/release）
#    mingw32-make distclean        清空整个 build/ 目录
#
#  VS Code 中无需手动敲这些命令:
#    Ctrl+Shift+B  构建 Debug
#    F5            构建并以 gdb 调试
#    Ctrl+F5       构建并直接运行
#    (见 .vscode/tasks.json 与 .vscode/launch.json)
# ============================================================

# ---- 可修改项 ----------------------------------------------
# 生成的可执行文件名（改这里即可改 exe 名字）
TARGET      ?= tactoe
# 构建类型: debug (默认) / release
BUILD       ?= debug
# ------------------------------------------------------------

SRC_DIR     := .
OBJ_DIR     := build/$(BUILD)/obj
BIN_DIR     := build/$(BUILD)
EXE         := $(BIN_DIR)/$(TARGET).exe

RAYLIB_DIR  := raylib

CXX         := g++
CXXFLAGS    := -std=c++17 -Wall -Wextra -MMD -MP -I$(RAYLIB_DIR)/include
LDFLAGS     := -L$(RAYLIB_DIR)/lib -static-libgcc -static-libstdc++
# MinGW 上使用 raylib 静态库必须链接的系统库
LDLIBS      := -lraylib -lopengl32 -lgdi32 -lwinmm

ifeq ($(BUILD),release)
  CXXFLAGS += -O2 -DNDEBUG
  LDFLAGS  += -mwindows   # release: 不弹出多余的控制台窗口
else
  CXXFLAGS += -g3 -O0 -DDEBUG
endif

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.DEFAULT_GOAL := all
.PHONY: all run clean distclean

all: $(EXE)

# 链接
$(EXE): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@
	@echo "[OK] 已生成 $@"

# 编译（自动创建中间目录）
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	@if not exist "$(subst /,\,$@)" mkdir "$(subst /,\,$@)"

# 构建并运行
run: $(EXE)
	@$(EXE)

# 只清理本 Makefile 生成的产物，保留 build/ 下的其他文件
clean:
	@if exist "build\debug\obj" rmdir /s /q "build\debug\obj"
	@if exist "build\debug\$(TARGET).exe" del /q "build\debug\$(TARGET).exe"
	@if exist "build\release\obj" rmdir /s /q "build\release\obj"
	@if exist "build\release\$(TARGET).exe" del /q "build\release\$(TARGET).exe"
	@echo "[OK] 已清理构建产物"

# 清空整个 build/ 目录（谨慎使用）
distclean:
	@if exist "build" rmdir /s /q "build"
	@echo "[OK] 已删除整个 build/ 目录"

# 头文件依赖（-MMD 生成）
-include $(DEPS)
