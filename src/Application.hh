#pragma once

class Application {
 private:
  inline Application() = default;
  Application(Application const&) = default;
  auto operator=(Application const&) -> Application& = default;
  Application(Application&&) = default;
  auto operator=(Application&&) -> Application& = default;

 public:
  static auto Get() -> Application& {
    static Application* inst = nullptr;
    if (inst == nullptr) {
      inst = new Application;
    }
    return *inst;
  }
  inline virtual ~Application() = default;
  inline virtual void Initialize() {}
  inline virtual void Update(float delta) {}
  inline virtual void Render(float ratio) {}
  inline virtual void Shutdown() {}
};
