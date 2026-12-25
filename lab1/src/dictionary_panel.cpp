#include "components.h"
#include "tree_dictionary.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <cstdint>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
struct DictionaryPanel {
    using Dictionary = IDictionary<int, std::string>;
    std::unique_ptr<Dictionary> dictionary = std::make_unique<TreeDictionary<int, std::string>>();
    int key = 8;
    std::string value;
    GenerationForm form;
    std::string status;

    template <class Action> void run(Action action) {
        try {
            action();
        } catch (const std::invalid_argument &) {
            status = "Ключ уже существует";
        } catch (const std::out_of_range &) {
            status = "Ключ не найден";
        } catch (const std::overflow_error &) {
            status = "Словарь заполнен";
        } catch (const std::exception &) {
            status = "Не удалось выполнить операцию";
        }
    }

    void draw_operations() {
        Dictionary &entries = *dictionary;
        ImGui::InputInt("Ключ", &key);
        ImGui::InputText("Значение", &value);
        if (ImGui::Button("Добавить"))
            run([this, &entries] {
                entries.Add(key, value);
                status = "Запись добавлена";
            });
        ImGui::SameLine();
        if (ImGui::Button("Найти"))
            run([this, &entries] {
                value = entries.Get(key);
                status = "Запись найдена";
            });
        if (ImGui::Button("Изменить"))
            run([this, &entries] {
                entries.Set(key, value);
                status = "Значение изменено";
            });
        ImGui::SameLine();
        if (ImGui::Button("Удалить"))
            run([this, &entries] {
                entries.Remove(key);
                status = "Запись удалена";
            });
    }

    void generate() {
        const std::int64_t range = static_cast<std::int64_t>(form.maximum) - form.minimum + 1;
        if (form.count < 0 || form.count > 100000) {
            status = "Количество записей должно быть от 0 до 100000";
            return;
        }
        if (range <= 0 || form.count > range) {
            status = "В диапазоне должно быть достаточно разных ключей";
            return;
        }

        auto next = std::make_unique<TreeDictionary<int, std::string>>();
        std::mt19937 random(form.seed);
        const std::int64_t first = static_cast<std::int64_t>(form.maximum) - form.count + 1;
        for (std::int64_t upper = first; upper <= form.maximum; ++upper) {
            std::uniform_int_distribution<int> pick(form.minimum, static_cast<int>(upper));
            int generated = pick(random);
            // При совпадении верхняя граница ещё свободна.
            if (next->ContainsKey(generated)) {
                generated = static_cast<int>(upper);
            }
            next->Add(generated, "Значение " + std::to_string(generated));
        }

        dictionary = std::move(next);
        status = "Словарь заполнен";
    }

    void draw() {
        ImGui::BeginChild("controls", ImVec2(340, 0), true);
        draw_operations();
        ImGui::Separator();
        if (form.draw()) {
            run([this] { generate(); });
        }
        ImGui::Separator();
        ImGui::TextWrapped("%s", status.c_str());
        ImGui::EndChild();

        ImGui::SameLine();
        draw_entry();
    }

    void draw_entry() {
        ImGui::BeginChild("view", ImVec2(0, 0), true);
        const Dictionary &entries = *dictionary;
        ImGui::Text("Записей: %zu", entries.GetCount());
        ImGui::Separator();
        ImGui::Text("Запись по ключу %d", key);
        if (entries.ContainsKey(key)) {
            const auto &stored = entries.Get(key);
            ImGui::TextWrapped("Значение: %s", stored.empty() ? "(пустая строка)" : stored.c_str());
        } else {
            ImGui::TextUnformatted("Записи нет");
        }
        ImGui::EndChild();
    }
};

} // namespace

void draw_dictionary_panel() {
    static DictionaryPanel panel;
    panel.draw();
}
