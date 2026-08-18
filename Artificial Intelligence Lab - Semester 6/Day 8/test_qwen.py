from transformers import AutoModelForCausalLM, AutoTokenizer, TextStreamer
import torch

model_name = "Qwen/Qwen2.5-1.5B-Instruct"

print(f"Loading {model_name}...")
tokenizer = AutoTokenizer.from_pretrained(model_name)
if torch.cuda.is_available():
    model = AutoModelForCausalLM.from_pretrained(
        model_name,
        dtype=torch.float16,
        device_map="auto",
    )
else:
    model = AutoModelForCausalLM.from_pretrained(
        model_name,
        dtype=torch.float32,
    )
    model.to("cpu")

def run_qwen(messages):
    text = tokenizer.apply_chat_template(
        messages,
        tokenize=False,
        add_generation_prompt=True,
    )

    model_inputs = tokenizer([text], return_tensors="pt").to(model.device)

    print("\nGenerating response (token wise)...")
    streamer = TextStreamer(tokenizer, skip_prompt=True, skip_special_tokens=True)

    generated_ids = model.generate(
        **model_inputs,
        max_new_tokens=256,
        do_sample=True,
        temperature=0.7,
        top_p=0.9,
        streamer=streamer,
    )

    generated_ids = [
        output_ids[len(input_ids):] for input_ids, output_ids in zip(model_inputs.input_ids, generated_ids)
    ]

    response = tokenizer.batch_decode(generated_ids, skip_special_tokens=True)[0]
    return response

if __name__ == "__main__":
    print("Model is loaded and ready.")
    print("Type 'exit' to quit, or 'reset' to clear chat history.")

    messages = [{"role": "system", "content": "You are a helpful AI assistant."}]

    while True:
        user_prompt = input("\nYou: ").strip()

        if not user_prompt:
            continue
        if user_prompt.lower() in {"exit", "quit"}:
            print("Closing chat session.")
            break
        if user_prompt.lower() in {"reset", "clear"}:
            messages = [{"role": "system", "content": "You are a helpful AI assistant."}]
            print("Chat history has been reset.")
            continue

        messages.append({"role": "user", "content": user_prompt})
        print("Assistant:")
        answer = run_qwen(messages)
        messages.append({"role": "assistant", "content": answer})
