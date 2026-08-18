import argparse
import json
import re
from typing import List, Tuple

import torch
from transformers import AutoModelForCausalLM, AutoTokenizer, TextStreamer

from mcts import MCTSSolver


MODEL_NAME = "Qwen/Qwen2.5-1.5B-Instruct"
SYSTEM_PROMPT = "You are a helpful AI assistant."


class QwenEngine:
    def __init__(self, model_name: str = MODEL_NAME):
        self.model_name = model_name
        print(f"Loading {model_name}...")
        self.tokenizer = AutoTokenizer.from_pretrained(model_name)

        if torch.cuda.is_available():
            self.model = AutoModelForCausalLM.from_pretrained(
                model_name,
                dtype=torch.float16,
                device_map="auto",
            )
        else:
            self.model = AutoModelForCausalLM.from_pretrained(
                model_name,
                dtype=torch.float32,
            )
            self.model.to("cpu")

    def run_chat(self, messages: List[dict], stream: bool = True, max_new_tokens: int = 256) -> str:
        text = self.tokenizer.apply_chat_template(
            messages,
            tokenize=False,
            add_generation_prompt=True,
        )
        model_inputs = self.tokenizer([text], return_tensors="pt").to(self.model.device)

        generation_args = {
            "max_new_tokens": max_new_tokens,
            "do_sample": True,
            "temperature": 0.7,
            "top_p": 0.9,
        }

        if stream:
            streamer = TextStreamer(self.tokenizer, skip_prompt=True, skip_special_tokens=True)
            generation_args["streamer"] = streamer

        generated_ids = self.model.generate(
            **model_inputs,
            **generation_args,
        )

        trimmed_ids = [
            output_ids[len(input_ids):]
            for input_ids, output_ids in zip(model_inputs.input_ids, generated_ids)
        ]
        response = self.tokenizer.batch_decode(trimmed_ids, skip_special_tokens=True)[0]
        return response


def _extract_numbered_candidates(raw_text: str, n: int) -> List[str]:
    lines = [line.strip() for line in raw_text.splitlines() if line.strip()]
    candidates = []

    for line in lines:
        cleaned = re.sub(r"^\d+[\).:-]?\s*", "", line).strip()
        if cleaned:
            candidates.append(cleaned)
        if len(candidates) >= n:
            break

    if not candidates:
        chunks = [part.strip() for part in raw_text.split("\n\n") if part.strip()]
        candidates = chunks[:n]

    return candidates[:n]


def _extract_json_object(raw_text: str) -> dict:
    match = re.search(r"\{.*\}", raw_text, flags=re.DOTALL)
    if not match:
        return {}
    try:
        return json.loads(match.group(0))
    except json.JSONDecodeError:
        return {}


def _last_step_text(state_text: str) -> str:
    marker = "Next step:"
    if marker in state_text:
        return state_text.split(marker)[-1].strip()
    return state_text.strip()


def _truncate(text: str, width: int = 140) -> str:
    compact = " ".join(text.split())
    if len(compact) <= width:
        return compact
    return compact[: width - 3] + "..."


def build_mcts_callbacks(engine: QwenEngine):
    def llm_generate_fn(state_text: str, n: int = 3) -> List[str]:
        prompt = (
            "You are generating the next reasoning step for a solver.\n"
            "Return exactly " + str(n) + " candidate next steps.\n"
            "Use one line per candidate.\n"
            "Do not provide final answer unless it is directly proven.\n\n"
            "Current reasoning state:\n"
            f"{state_text}\n\n"
            "Candidates:"
        )
        messages = [
            {"role": "system", "content": SYSTEM_PROMPT},
            {"role": "user", "content": prompt},
        ]
        raw = engine.run_chat(messages, stream=False, max_new_tokens=220)
        candidate_steps = _extract_numbered_candidates(raw, n)

        expanded_states = []
        for step in candidate_steps:
            expanded_states.append(f"{state_text}\nNext step: {step}")
        return expanded_states

    def llm_evaluate_fn(state_text: str) -> Tuple[float, bool]:
        prompt = (
            "Evaluate the current reasoning state for correctness and progress.\n"
            "Respond with JSON only, using this schema:\n"
            "{\"score\": <number between 0 and 1>, \"done\": <true or false>}\n\n"
            "Reasoning state:\n"
            f"{state_text}"
        )
        messages = [
            {"role": "system", "content": SYSTEM_PROMPT},
            {"role": "user", "content": prompt},
        ]
        raw = engine.run_chat(messages, stream=False, max_new_tokens=120)
        obj = _extract_json_object(raw)

        score = obj.get("score", 0.2)
        done = obj.get("done", False)

        try:
            score = float(score)
        except (TypeError, ValueError):
            score = 0.2

        score = max(0.0, min(1.0, score))
        done = bool(done)
        return score, done

    return llm_generate_fn, llm_evaluate_fn


def run_plain_chat(engine: QwenEngine) -> None:
    print("Model is loaded and ready.")
    print("Mode: Plain chat (no Monte Carlo Tree Search)")
    print("Type 'exit' to quit, or 'reset' to clear chat history.")

    messages = [{"role": "system", "content": SYSTEM_PROMPT}]

    while True:
        user_prompt = input("\nYou: ").strip()

        if not user_prompt:
            continue
        if user_prompt.lower() in {"exit", "quit"}:
            print("Closing chat session.")
            break
        if user_prompt.lower() in {"reset", "clear"}:
            messages = [{"role": "system", "content": SYSTEM_PROMPT}]
            print("Chat history has been reset.")
            continue

        messages.append({"role": "user", "content": user_prompt})
        print("Assistant:")
        answer = engine.run_chat(messages, stream=True)
        messages.append({"role": "assistant", "content": answer})


def run_mcts_chat(engine: QwenEngine) -> None:
    print("Model is loaded and ready.")
    print("Mode: Monte Carlo Tree Search assisted chat")
    print("Type 'exit' to quit.")

    llm_generate_fn, llm_evaluate_fn = build_mcts_callbacks(engine)
    solver = MCTSSolver(
        llm_generate_fn=llm_generate_fn,
        llm_evaluate_fn=llm_evaluate_fn,
        max_iterations=6,
        max_generations_per_node=3,
        max_rollout_depth=1,
    )

    while True:
        question = input("\nYou: ").strip()
        if not question:
            continue
        if question.lower() in {"exit", "quit"}:
            print("Closing chat session.")
            break

        initial_state = f"Question: {question}\nReasoning:"
        best_path, root = solver.search(initial_state, return_tree=True)
        best_state = best_path[-1] if best_path else initial_state

        print("\nReasoning space summary:")
        root_stats = solver.get_root_child_stats(root)
        if not root_stats:
            print("No branches were generated.")
        else:
            max_rows = min(5, len(root_stats))
            for index in range(max_rows):
                row = root_stats[index]
                branch_text = _truncate(_last_step_text(row["state_text"]))
                print(
                    f"[{index + 1}] visits={row['visits']}, avg_score={row['average_value']:.3f}, "
                    f"terminal={row['is_terminal']}"
                )
                print(f"    step: {branch_text}")

        print("\nChosen path:")
        for step_index, state in enumerate(best_path[1:], start=1):
            step_text = _truncate(_last_step_text(state), width=160)
            print(f"{step_index}. {step_text}")

        print("\nAssistant (via search):")
        final_prompt = (
            "Use the reasoning state below to provide a concise final answer.\n"
            "If reasoning appears incorrect, fix it before finalizing.\n\n"
            f"{best_state}"
        )
        final_messages = [
            {"role": "system", "content": SYSTEM_PROMPT},
            {"role": "user", "content": final_prompt},
        ]
        _ = engine.run_chat(final_messages, stream=True)


def parse_arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Run Qwen in plain mode or Monte Carlo Tree Search mode.")
    parser.add_argument(
        "-m",
        "--mcts",
        action="store_true",
        help="Enable Monte Carlo Tree Search mode. Omit this flag for plain chat mode.",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_arguments()
    engine = QwenEngine()

    if args.mcts:
        run_mcts_chat(engine)
    else:
        run_plain_chat(engine)


if __name__ == "__main__":
    main()
