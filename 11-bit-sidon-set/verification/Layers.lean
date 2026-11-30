import Lean

/- Formal core of the four-coset join. Work in F₂² × F₂⁹; a pair sum is
   componentwise XOR. Points in a quadruple are written in lexicographic
   order, so each unordered four-point configuration has one orientation. -/
namespace Sidon11.Layers

abbrev Tag := Fin 4
abbrev Low := Fin 512
abbrev Family := Tag → Low → Prop

def precedes (a : Tag) (x : Low) (b : Tag) (y : Low) :=
  a < b ∨ (a = b ∧ x < y)

def lowHit (x y z w : Low) : Prop := x.val ^^^ y.val = z.val ^^^ w.val

def Free (s : Family) := ∀ a b c d x y z w,
  s a x → s b y → s c z → s d w →
  precedes a x b y → precedes b y c z → precedes c z d w →
  (a.val ^^^ b.val = c.val ^^^ d.val) → ¬ lowHit x y z w

def Within (s : Family) := ∀ a x y z w,
  s a x → s a y → s a z → s a w → x < y → y < z → z < w → ¬ lowHit x y z w

def Between (s : Family) := ∀ a b x y z w,
  a < b → s a x → s a y → s b z → s b w → x < y → z < w → ¬ lowHit x y z w

def Across (s : Family) := ∀ x y z w,
  s 0 x → s 1 y → s 2 z → s 3 w → ¬ lowHit x y z w

private theorem tag_cases : ∀ a b c d : Tag, a ≤ b → b ≤ c → c ≤ d →
    a.val ^^^ b.val = c.val ^^^ d.val →
    (a=b ∧ c=d) ∨ (a=0 ∧ b=1 ∧ c=2 ∧ d=3) := by decide

private theorem diagonal : ∀ a b : Tag,
    a.val ^^^ a.val = b.val ^^^ b.val := by decide

private theorem before_tag {a b x y} (h : precedes a x b y) : a ≤ b := by
  rcases h with h | ⟨rfl, _⟩
  · exact Nat.le_of_lt h
  · exact Nat.le_refl _

private theorem same_tag {a x y} (h : precedes a x a y) : x < y := by
  rcases h with h | ⟨_, h⟩
  · exact False.elim (Nat.lt_irrefl _ h)
  · exact h

theorem free_iff_layer_tests (s : Family) : Free s ↔ Within s ∧ Between s ∧ Across s := by
  constructor
  · intro h
    refine ⟨?_, ?_, ?_⟩
    · intro a x y z w hx hy hz hw xy yz zw
      exact h a a a a x y z w hx hy hz hw (.inr ⟨rfl,xy⟩)
        (.inr ⟨rfl,yz⟩) (.inr ⟨rfl,zw⟩) rfl
    · intro a b x y z w ab hx hy hz hw xy zw
      exact h a a b b x y z w hx hy hz hw (.inr ⟨rfl,xy⟩)
        (.inl ab) (.inr ⟨rfl,zw⟩) (diagonal a b)
    · intro x y z w hx hy hz hw
      exact h 0 1 2 3 x y z w hx hy hz hw (.inl (by decide))
        (.inl (by decide)) (.inl (by decide)) (by decide)
  · rintro ⟨within,between,across⟩ a b c d x y z w hx hy hz hw ab bc cd hit
    rcases tag_cases a b c d (before_tag ab) (before_tag bc) (before_tag cd) hit with
      ⟨rfl,rfl⟩ | ⟨rfl,rfl,rfl,rfl⟩
    · rcases bc with strict | ⟨rfl,yz⟩
      · exact between _ _ _ _ _ _ strict hx hy hz hw (same_tag ab) (same_tag cd)
      · exact within _ _ _ _ _ hx hy hz hw (same_tag ab) yz (same_tag cd)
    · exact across x y z w hx hy hz hw

#print axioms free_iff_layer_tests
end Sidon11.Layers
