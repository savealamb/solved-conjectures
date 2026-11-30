import Lean

/- Arithmetic part of the section reduction. The inputs are the absolute
   character sums. Their moment identities and parity counts are hypotheses
   here; the derivation from a Sidon set is given in the companion paper. -/
namespace Sidon11.Sections

def second : List Nat → Nat
  | [] => 0
  | x :: xs => x*x + second xs

def fourth : List Nat → Nat
  | [] => 0
  | x :: xs => x*x*(x*x) + fourth xs

def twoModFour : List Nat → Nat
  | [] => 0
  | x :: xs => (if x % 4 = 2 then 1 else 0) + twoModFour xs

private theorem smallOdd (xs : List Nat)
    (small : ∀ x ∈ xs, x ≤ 9) : fourth xs ≤ 81 * second xs := by
  induction xs with
  | nil => decide
  | cons x xs ih =>
    have hx := small x (by simp)
    have hxx : x*x ≤ 9*9 := Nat.mul_le_mul hx hx
    have hx4 := Nat.mul_le_mul_right (x*x) hxx
    have rest := ih (fun y hy => small y (by simp [hy]))
    simp only [fourth, second, Nat.mul_add]
    omega

theorem section30 (xs : List Nat) (odd : ∀ x ∈ xs, x % 2 = 1)
    (moment2 : second xs = 2048*49 - 49^2)
    (moment4 : fourth xs = 2048*(3*49^2 - 2*49) - 49^4) :
    ∃ x ∈ xs, 30 ≤ (49+x)/2 := by
  apply Classical.byContradiction
  intro h
  have bound : ∀ x ∈ xs, x ≤ 9 := by
    intro x hx
    have no : ¬30 ≤ (49+x)/2 := fun large => h ⟨x,hx,large⟩
    have := odd x hx
    omega
  have := smallOdd xs bound
  omega

private theorem smallEven (xs : List Nat) (small : ∀ x ∈ xs, x ≤ 8) :
    fourth xs + 240 * twoModFour xs ≤ 64 * second xs := by
  induction xs with
  | nil => decide
  | cons x xs ih =>
    have hx := small x (by simp)
    have rest := ih (fun y hy => small y (by simp [hy]))
    have contribution :
        x*x*(x*x) + 240*(if x%4 = 2 then 1 else 0) ≤ 64*(x*x) := by
      have cases : x=0 ∨ x=1 ∨ x=2 ∨ x=3 ∨ x=4 ∨ x=5 ∨ x=6 ∨ x=7 ∨ x=8 := by omega
      rcases cases with h|h|h|h|h|h|h|h|h <;> subst x <;> decide
    simp only [fourth, second, twoModFour, Nat.mul_add]
    omega

theorem section20 (xs : List Nat) (even : ∀ x ∈ xs, x % 2 = 0)
    (parityCount : 511 ≤ twoModFour xs)
    (moment2 : second xs = 1024*30 - 30^2)
    (moment4 : fourth xs = 1024*(3*30^2 - 2*30) - 30^4) :
    ∃ x ∈ xs, 20 ≤ (30+x)/2 := by
  apply Classical.byContradiction
  intro h
  have bound : ∀ x ∈ xs, x ≤ 8 := by
    intro x hx
    have no : ¬20 ≤ (30+x)/2 := fun large => h ⟨x,hx,large⟩
    have := even x hx
    omega
  have := smallEven xs bound
  omega

/-- Eight parallel cosets make up the whole space. If the distinguished
    one has b points, each of the other seven has at most m-b points. -/
theorem coset_filter {m b : Nat} (others : List Nat)
    (count : others.length = 7) (cover : 49 = b + others.foldr Nat.add 0)
    (cap : ∀ k ∈ others, b+k ≤ m) : 49 ≤ b + 7*(m-b) := by
  have bound (ys : List Nat) (hc : ∀ k ∈ ys, b+k ≤ m) :
      ys.foldr Nat.add 0 ≤ ys.length*(m-b) := by
    induction ys with
    | nil => simp
    | cons y ys ih =>
      have hy := hc y (by simp)
      have rest := ih (fun z hz => hc z (by simp [hz]))
      simp only [List.foldr, List.length_cons, Nat.succ_mul]
      change y + ys.foldr Nat.add 0 ≤ ys.length*(m-b) + (m-b)
      exact Nat.add_comm _ _ ▸ Nat.add_le_add rest (Nat.le_sub_of_add_le' hy)
  have last := bound others cap
  rw [count] at last
  exact cover ▸ Nat.add_le_add_left last b

#print axioms section30
#print axioms section20
#print axioms coset_filter
end Sidon11.Sections
