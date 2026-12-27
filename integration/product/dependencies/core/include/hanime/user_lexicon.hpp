#pragma once
// SPDX-License-Identifier: Apache-2.0
#include "hanime/paged_shared_resource.hpp"

namespace hanime {
// Borrowed immutable view. Its owner retires the view before destroying any
// mapping, and outlives all consumers. No persistent identity is a numeric ref.
struct UserFact {
  StableLexemeKey key;
  RuntimeLexemeRef ref;
  std::int32_t base;
  std::int32_t weight{}; // Local, priced once against this scheme and code.
  bool local{};
};
inline bool extra_weight(std::int64_t floor, std::int32_t base, std::uint32_t ordinal, std::int32_t& result) {
  if (floor<=2LL*INT32_MIN || floor>2LL*INT32_MAX || ordinal==UINT32_MAX) return false;
  const auto weight=floor-1-base;
  if (weight<INT32_MIN || weight>INT32_MAX) return false;
  result=static_cast<std::int32_t>(weight);
  return true;
}
struct UserRange {
  const UserFact* rows{};
  std::size_t size{};
  // Pin exactly this hit bucket through ranking, including asynchronous rechecks.
  std::shared_ptr<const void> owner{};
  bool failed{};
  bool contains(RuntimeLexemeRef ref, const StableLexemeKey& key) const {
    for (std::size_t i=0; i<size; ++i)
      if (rows[i].ref==ref && rows[i].key==key) return true;
    return false;
  }
};
struct RankItem;
struct UserLexicon {
  static constexpr std::size_t BucketLimit=4096; // Test envelope, independent of CountBatch.
  virtual bool filtered() const {return false;}
  // Scheme + authenticated base range uniquely identifies the complete code.
  // Implementations without a reverse index stay on the safe path.
  virtual bool filtered_range(std::string_view,std::uint32_t) const {return filtered();}
  virtual bool hidden(const StableLexemeKey&) const {return false;}
  UserLexicon()=default;
  UserLexicon(const UserLexicon&)=delete;
  UserLexicon& operator=(const UserLexicon&)=delete;
 protected:
  std::shared_ptr<const void> edition{std::make_shared<char>(0)};
 public:
  const std::shared_ptr<const void>& identity=edition;
  // Optional bounded replay storage in the product allocator. The ranking
  // lifetime owns the allocation and releases it even after view retirement.
  virtual RankItem* allocate_replay(std::size_t) const {return nullptr;}
  virtual void free_replay(RankItem*) const {}
  virtual bool current(const PagedSharedResource&) const=0;
  virtual UserRange lookup(std::string_view scheme, std::string_view code) const=0;
  virtual std::string_view text(RuntimeLexemeRef, const StableLexemeKey&) const=0;
 protected:
  ~UserLexicon()=default;
};
} // namespace hanime
