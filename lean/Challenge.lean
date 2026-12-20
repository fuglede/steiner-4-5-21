import Std

/-!
# Does a Steiner system S(4, 5, 21) exist?

The two theorems are alternative Comparator targets. Select just one.
A solution can copy the definitions below and prove the chosen target
without importing the admitted statements.
-/

namespace Steiner

/-- Characteristic functions represent unordered subsets without repetitions. -/
abbrev Subset21 := Fin 21 → Bool

/-- Count each of the 21 points once if it belongs to the subset. -/
def size (s : Subset21) : Nat :=
  ((List.finRange 21).filter s).length

def contained (s b : Subset21) : Prop :=
  ∀ i, s i = true → b i = true

/-- A family of five-element blocks covering every four-element subset
exactly once. Equality of blocks is equality of their characteristic functions. -/
def IsSystem (blocks : Subset21 → Prop) : Prop :=
  (∀ b, blocks b → size b = 5) ∧
  ∀ s, size s = 4 →
    ∃ b, blocks b ∧ contained s b ∧
      ∀ c, blocks c → contained s c → c = b

def Exists4521 : Prop := ∃ blocks, IsSystem blocks

end Steiner

namespace Challenge

theorem exists_steiner : Steiner.Exists4521 := by
  sorry

theorem no_steiner : ¬ Steiner.Exists4521 := by
  sorry

end Challenge
