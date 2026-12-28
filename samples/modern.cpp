// モダンなC++: 在庫管理（ヘッダーなしで開けます）
namespace shop {

using ItemId = unsigned int;              // using での型エイリアス
template <typename T> using Ref = const T&; // テンプレートの型エイリアス
typedef long long money_t;                // typedef での型エイリアス

enum class Kind : unsigned char { Tool, Food };
constexpr int kLimit = 10;

struct Item {
    ItemId id{};
    Kind kind = Kind::Tool;
    money_t price = 0;
    [[nodiscard]] constexpr bool expensive() const noexcept { return price > 1'000; }
    bool operator==(Ref<Item> other) const { return id == other.id; }
};

template <typename T, int N>
class Shelf final {
public:
    Shelf() = default;
    Shelf(const Shelf&) = delete; // コピー禁止。危険ではないので赤くしない

    template <typename F>
    void each(F&& visit) {
        for (auto& item : items_) visit(item);
    }
    static constexpr int size() { return N; }

private:
    T items_[N]{};
};

template <typename... Ts>
constexpr auto total(const Ts&... items) { return (items.price + ... + 0); }

} // namespace shop

int main() {
    using namespace shop;
    Shelf<Item, 4> shelf;
    money_t sum = 0;
    shelf.each([&sum](Ref<Item> item) { sum += item.price; });

    auto [id, kind, price] = Item{1, Kind::Food, 250};
    Item* raw = new Item{id, kind, price};
    auto* bytes = reinterpret_cast<unsigned char*>(raw);
    const Item* fixed = raw;
    const_cast<Item*>(fixed)->price = bytes[0];
    if (*raw == *fixed) sum += total(*raw);
    delete raw;
    return sum > kLimit ? 0 : 1;
}
